# Tu primer algoritmo

Un **algoritmo** es una lista de pasos para resolver algo, como una receta. En PSeInt se escriben en español y la computadora los sigue en orden.

No se necesitan conocimientos previos. Para empezar, abrí PSeInt Nova.

## 1. Saludar

Borrá lo que haya en el editor y escribí esto:

```
Algoritmo saludo
	Escribir "Hola! Como te llamas?"
	Leer nombre
	Escribir "Mucho gusto, ", nombre
FinAlgoritmo
```

Presioná **F9** (o el triángulo verde ▶). En la ventana que se abre, escribí tu nombre y presioná Enter.

- `Escribir` muestra algo en pantalla.
- `Leer` espera lo que escribas y lo guarda en una **variable** (acá, `nombre`).
- El texto va entre comillas; las variables, sin comillas.

## 2. Decidir

Ahora el programa calcula un promedio y decide según el resultado:

```
Algoritmo notas
	Escribir "Primera nota:"
	Leer nota1
	Escribir "Segunda nota:"
	Leer nota2
	promedio <- (nota1 + nota2) / 2
	Si promedio >= 6 Entonces
		Escribir "Aprobado con ", promedio
	SiNo
		Escribir "A recuperar: ", promedio
	FinSi
FinAlgoritmo
```

Probalo con 7 y 8; después con 3 y 4. ¿Qué cambia?

- `<-` significa "guardá en": primero se calcula la cuenta y después se guarda.
- `Si ... Entonces ... SiNo ... FinSi` elige uno de dos caminos.
- La variable `promedio` no puede llamarse igual que el algoritmo.

## 3. Repetir

```
Algoritmo tabla
	Para i <- 1 Hasta 10 Hacer
		Escribir "7 x ", i, " = ", 7 * i
	FinPara
FinAlgoritmo
```

`Para` repite lo de adentro mientras `i` va de 1 a 10.

## 4. Seguir la ejecución

- **F5** ejecuta paso a paso: ves qué línea corre en cada momento.
- **F7** muestra el diagrama de flujo del algoritmo.

## 5. Ejercicios propuestos

1. Pedí dos números y mostrá cuál es el más grande.
2. Pedí un número y mostrá su tabla de multiplicar.
3. Sumá los números del 1 al 100.

Si algo aparece marcado en rojo, leé el mensaje: dice en qué línea está el problema.

Hay más algoritmos de ejemplo en **Ayuda → Ejemplos**.
