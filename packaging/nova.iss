; Instalador de Windows, por usuario y sin administrador (D-040).
; ISCC /DVersion=X /DArch=x64|arm64 /DSource=<carpeta del paquete portable> packaging\nova.iss

[Setup]
AppId={{8F0E6C2B-5B7B-4E43-9E55-2D6B0C6C9A41}
AppName=PSeInt Nova
AppVersion={#Version}
AppPublisherURL=https://github.com/circularnatural/pseint-nova
DefaultDirName={localappdata}\Programs\PSeInt Nova
PrivilegesRequired=lowest
DisableProgramGroupPage=yes
OutputDir=..\dist
OutputBaseFilename=PSeInt-Nova-{#Version}-windows-{#Arch}-setup
SetupIconFile={#Source}\imgs\icon.ico
UninstallDisplayIcon={app}\wxPSeInt.exe
ChangesAssociations=yes
#if Arch == "arm64"
ArchitecturesAllowed=arm64
ArchitecturesInstallIn64BitMode=arm64
#else
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
#endif

[Languages]
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"

[Tasks]
Name: "desktopicon"; Description: "Crear un acceso en el escritorio"; Flags: unchecked
Name: "psc"; Description: "Abrir los archivos .psc con PSeInt Nova"; Flags: unchecked

[Files]
Source: "{#Source}\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion

[Icons]
Name: "{autoprograms}\PSeInt Nova"; Filename: "{app}\wxPSeInt.exe"; WorkingDir: "{app}"
Name: "{autodesktop}\PSeInt Nova"; Filename: "{app}\wxPSeInt.exe"; WorkingDir: "{app}"; Tasks: desktopicon

[Registry]
Root: HKA; Subkey: "Software\Classes\.psc"; ValueType: string; ValueData: "PSeIntNova.psc"; Flags: uninsdeletevalue uninsdeletekeyifempty; Tasks: psc
Root: HKA; Subkey: "Software\Classes\PSeIntNova.psc"; ValueType: string; ValueData: "Algoritmo de PSeInt"; Flags: uninsdeletekey; Tasks: psc
Root: HKA; Subkey: "Software\Classes\PSeIntNova.psc\DefaultIcon"; ValueType: string; ValueData: "{app}\wxPSeInt.exe,0"; Tasks: psc
Root: HKA; Subkey: "Software\Classes\PSeIntNova.psc\shell\open\command"; ValueType: string; ValueData: """{app}\wxPSeInt.exe"" ""%1"""; Tasks: psc

[Code]
var
  Viejos: TArrayOfString; // la lista de la version instalada, leida antes de copiar

const
  REPARSE = $400;
  ABIERTO = 'PSeInt Nova está abierto. Cerralo y probá de nuevo.';

function Bloqueado(Archivo: String): Boolean;
var
  S: TFileStream;
begin
  Result := False;
  if FileExists(Archivo) then
  try
    S := TFileStream.Create(Archivo, fmOpenReadWrite or fmShareExclusive);
    S.Free;
  except
    Result := True;
  end;
end;

// un .exe en ejecucion no se puede abrir para escribir
function EnUso(Dir: String): Boolean;
begin
  Result := Bloqueado(Dir + '\wxPSeInt.exe') or Bloqueado(Dir + '\psterm.exe') or Bloqueado(Dir + '\psdraw3.exe')
    or Bloqueado(Dir + '\psdrawE.exe') or Bloqueado(Dir + '\pseint.exe') or Bloqueado(Dir + '\pseval.exe')
    or Bloqueado(Dir + '\psexport.exe');
end;

function Vacia(Dir: String): Boolean;
var
  R: TFindRec;
begin
  Result := True;
  if FindFirst(Dir + '\*', R) then
  try
    repeat
      if (R.Name <> '.') and (R.Name <> '..') then Result := False;
    until not FindNext(R);
  finally
    FindClose(R);
  end;
end;

// devuelve el motivo por el que no se puede instalar en Dir, o vacio
function Rechazo(Dir: String): String;
var
  Existia: Boolean;
  Prueba: String;
begin
  Result := '';
  Existia := DirExists(Dir);
  if Existia and not FileExists(Dir + '\nova-paquete') and not Vacia(Dir) then
    Result := 'Esa carpeta no está vacía y no es una instalación de PSeInt Nova. Elegí otra.'
  else if EnUso(Dir) then
    Result := ABIERTO
  else
  begin
    Prueba := Dir + '\nova-prueba.tmp';
    if ForceDirectories(Dir) and SaveStringToFile(Prueba, 'x', False) then
      DeleteFile(Prueba)
    else
      Result := 'No se puede escribir en esa carpeta. Elegí otra.';
    if not Existia then RemoveDir(Dir);
  end;
end;

// alguna carpeta entre Dir y el archivo es un enlace: no se borra a traves de ella
function PorEnlace(Dir, F: String): Boolean;
var
  R: TFindRec;
  P: Integer;
begin
  Result := False;
  P := Pos('\', F);
  while (P > 0) and not Result do
  begin
    Dir := Dir + '\' + Copy(F, 1, P - 1);
    Delete(F, 1, P);
    if FindFirst(Dir, R) then
    begin
      Result := R.Attributes and REPARSE <> 0;
      FindClose(R);
    end;
    P := Pos('\', F);
  end;
end;

function Figura(Lineas: TArrayOfString; Linea: String): Boolean;
var
  I: Integer;
begin
  Result := False;
  for I := 0 to GetArrayLength(Lineas) - 1 do
    if CompareText(Trim(Lineas[I]), Linea) = 0 then Result := True;
end;

// borra los archivos listados que no esten en Quedan; nunca rutas absolutas ni con ..
procedure BorrarListados(Dir: String; Lineas, Quedan: TArrayOfString);
var
  I: Integer;
  F: String;
begin
  for I := 0 to GetArrayLength(Lineas) - 1 do
  begin
    F := Trim(Lineas[I]);
    if Figura(Quedan, F) then continue;
    StringChangeEx(F, '/', '\', True);
    if (F <> '') and (F[1] <> '\') and (Pos(':', F) = 0) and (Pos('\..\', '\' + F + '\') = 0) and not PorEnlace(Dir, F) then
      DeleteFile(Dir + '\' + F);
  end;
end;

// restos del actualizador y carpetas que quedaron vacias; no sigue enlaces
procedure Limpiar(Dir: String);
var
  R: TFindRec;
begin
  if FindFirst(Dir + '\*', R) then
  try
    repeat
      if (R.Name <> '.') and (R.Name <> '..') and (R.Attributes and REPARSE = 0) then
      begin
        if R.Attributes and FILE_ATTRIBUTE_DIRECTORY <> 0 then
        begin
          Limpiar(Dir + '\' + R.Name);
          RemoveDir(Dir + '\' + R.Name);
        end
        else if (Length(R.Name) > 9) and (CompareText(Copy(R.Name, Length(R.Name) - 8, 9), '.nova-old') = 0) then
          DeleteFile(Dir + '\' + R.Name);
      end;
    until not FindNext(R);
  finally
    FindClose(R);
  end;
end;

function NextButtonClick(CurPageID: Integer): Boolean;
var
  Motivo: String;
begin
  Result := True;
  if CurPageID = wpSelectDir then
  begin
    Motivo := Rechazo(RemoveBackslashUnlessRoot(WizardDirValue));
    if Motivo <> '' then
    begin
      SuppressibleMsgBox(Motivo, mbError, MB_OK, IDOK);
      Result := False;
    end;
  end;
end;

// tambien corre en modo silencioso
function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  Dir: String;
begin
  Dir := RemoveBackslashUnlessRoot(ExpandConstant('{app}'));
  Result := Rechazo(Dir);
  // nada se borra antes de copiar: si la instalacion se corta, queda la version anterior
  SetArrayLength(Viejos, 0);
  if (Result = '') and FileExists(Dir + '\nova-paquete') then LoadStringsFromFile(Dir + '\nova-archivos.txt', Viejos);
end;

// al reinstalar, quita lo que la version nueva ya no trae
procedure CurStepChanged(CurStep: TSetupStep);
var
  Dir: String;
  Nuevos: TArrayOfString;
begin
  Dir := ExpandConstant('{app}');
  if (CurStep = ssPostInstall) and LoadStringsFromFile(Dir + '\nova-archivos.txt', Nuevos) then
    BorrarListados(Dir, Viejos, Nuevos);
end;

function InitializeUninstall: Boolean;
begin
  Result := not EnUso(ExpandConstant('{app}'));
  if not Result then SuppressibleMsgBox(ABIERTO, mbError, MB_OK, IDOK);
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
var
  Dir: String;
  Lineas, Ninguno: TArrayOfString;
begin
  Dir := ExpandConstant('{app}');
  if CurUninstallStep = usUninstall then
  begin
    SetArrayLength(Ninguno, 0);
    if LoadStringsFromFile(Dir + '\nova-archivos.txt', Lineas) then BorrarListados(Dir, Lineas, Ninguno);
    DelTree(Dir + '\.nova-update', True, True, True);
    Limpiar(Dir);
  end;
end;
