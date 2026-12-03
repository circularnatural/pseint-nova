#ifndef NOVA_UPDATE_CORE_H
#define NOVA_UPDATE_CORE_H
// Logica del actualizador sin wxWidgets, para poder probarla sola (test/nova).
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <sstream>
#include <string>
#include <vector>

namespace nova {

// "v0.8.1" -> "0.8.1". Vacio si trae algo mas que numeros y puntos: se usa en rutas y URLs.
inline std::string CleanVersion(std::string v) {
	if (!v.empty() && v[0]=='v') v.erase(0,1);
	if (v.empty() || v.size()>32 || !isdigit((unsigned char)v[0]) || !isdigit((unsigned char)v.back())) return "";
	for (char c : v) if (!isdigit((unsigned char)c) && c!='.') return "";
	return v;
}

inline bool IsNewer(const std::string &candidate, const std::string &current) {
	std::string a = CleanVersion(candidate), b = CleanVersion(current);
	if (a.empty() || b.empty()) return false;
	std::istringstream x(a), y(b);
	for (int i=0;i<4;i++) {
		long long n=0, m=0; char dot;
		if (!(x>>n)) n=0; else x>>dot;
		if (!(y>>m)) m=0; else y>>dot;
		if (n!=m) return n>m;
	}
	return false;
}

inline void Utf8(std::string &out, unsigned long c) {
	if (c<0x80) out+=char(c);
	else if (c<0x800) { out+=char(0xC0|(c>>6)); out+=char(0x80|(c&63)); }
	else if (c<0x10000) { out+=char(0xE0|(c>>12)); out+=char(0x80|((c>>6)&63)); out+=char(0x80|(c&63)); }
	else { out+=char(0xF0|(c>>18)); out+=char(0x80|((c>>12)&63)); out+=char(0x80|((c>>6)&63)); out+=char(0x80|(c&63)); }
}

// Valor de la primera clave "key": "..." (alcanza para tag_name y body de la API de GitHub).
inline std::string JsonString(const std::string &json, const std::string &key) {
	size_t p = json.find("\""+key+"\"");
	if (p==std::string::npos) return "";
	p += key.size()+2;
	while (p<json.size() && (isspace((unsigned char)json[p]) || json[p]==':')) p++;
	if (p>=json.size() || json[p]!='"') return "";
	auto hex4 = [&](size_t at) -> long {
		if (at+4>json.size()) return -1;
		for (size_t i=at;i<at+4;i++) if (!isxdigit((unsigned char)json[i])) return -1;
		return std::stol(json.substr(at,4),nullptr,16);
	};
	std::string out;
	for (p++; p<json.size(); p++) {
		char c = json[p];
		if (c=='"') return out;
		if (c!='\\') { out+=c; continue; }
		if (++p>=json.size()) break;
		c = json[p];
		if (c=='n') out+='\n';
		else if (c=='t') out+='\t';
		else if (c=='r' || c=='b' || c=='f') continue;
		else if (c=='u') {
			long u = hex4(p+1);
			if (u<0) return "";
			p+=4;
			if (u>=0xD800 && u<0xDC00 && p+2<json.size() && json[p+1]=='\\' && json[p+2]=='u') {
				long low = hex4(p+3);
				if (low>=0xDC00 && low<0xE000) { u = 0x10000+((u-0xD800)<<10)+(low-0xDC00); p+=6; }
			}
			Utf8(out,u);
		} else out+=c;
	}
	return ""; // texto cortado
}

// De las notas de la version interesa lo que va despues de "## Cambios" (docs/NOTAS-RELEASE.md).
inline std::string Changes(const std::string &body) {
	const std::string mark = "## Cambios\n";
	size_t p = body.find(mark);
	return p==std::string::npos ? body : body.substr(p+mark.size());
}

// Version en la pagina releases/latest de GitHub (sin el limite de la API). Vacio si no hay.
inline std::string PageVersion(const std::string &html) {
	size_t p = html.find("property=\"og:url\" content=\"");
	if (p==std::string::npos) return "";
	const std::string mark = "/releases/tag/";
	p = html.find(mark,p);
	if (p==std::string::npos) return "";
	p += mark.size();
	size_t end = html.find('"',p);
	return end==std::string::npos ? "" : CleanVersion(html.substr(p,end-p));
}

// Notas en markdown a texto: saca **, ` y deja solo el texto de los enlaces.
inline std::string PlainText(const std::string &md) {
	std::string out;
	for (size_t i=0;i<md.size();i++) {
		if (md[i]=='`' || md[i]=='\r') continue;
		if (md.compare(i,2,"**")==0) { i++; continue; }
		if (md[i]=='[') {
			size_t mid = md.find("](",i), end = mid==std::string::npos ? mid : md.find(')',mid);
			if (end!=std::string::npos && md.find('\n',i)>end) { out += PlainText(md.substr(i+1,mid-i-1)); i = end; continue; }
		}
		out += md[i];
	}
	return out;
}

// Hash en la salida de sha256sum ("hash  archivo") o de certutil (el hash solo en su renglon).
inline std::string FindSha256(const std::string &text) {
	std::istringstream in(text);
	std::string line;
	auto is_hash = [](const std::string &s) {
		return s.size()==64 && std::all_of(s.begin(),s.end(),[](char c){ return isxdigit((unsigned char)c)!=0; });
	};
	while (std::getline(in,line)) {
		std::string first, joined;
		std::istringstream(line) >> first;
		for (char c : line) if (!isspace((unsigned char)c)) joined += char(tolower((unsigned char)c));
		std::transform(first.begin(),first.end(),first.begin(),[](char c){ return char(tolower((unsigned char)c)); });
		if (is_hash(first)) return first;
		if (is_hash(joined)) return joined;
	}
	return "";
}

const char *const OLD_SUFFIX = ".nova-old";

// Mueve cada archivo de 'from' sobre 'to' (mismo disco). Lo reemplazado queda como *.nova-old: se puede
// renombrar un programa en ejecucion, tambien en Windows. Si algo falla se deshace todo y devuelve el motivo.
inline std::string SwapIn(const std::filesystem::path &from, const std::filesystem::path &to) {
	namespace fs = std::filesystem;
	std::vector<std::pair<fs::path,bool>> done; // destino, habia uno antes
	try {
		std::vector<fs::path> files;
		for (const auto &e : fs::recursive_directory_iterator(from))
			if (e.is_symlink() || !e.is_directory()) files.push_back(e.path());
		for (const fs::path &f : files) {
			fs::path dest = to / f.lexically_relative(from), old = dest;
			old += OLD_SUFFIX;
			fs::create_directories(dest.parent_path());
			bool existed = fs::exists(fs::symlink_status(dest));
			if (existed) { fs::remove(old); fs::rename(dest,old); }
			done.emplace_back(dest,existed);
			fs::rename(f,dest);
		}
		return "";
	} catch (const std::exception &e) {
		std::error_code ec;
		for (auto it=done.rbegin(); it!=done.rend(); ++it) {
			fs::path old = it->first; old += OLD_SUFFIX;
			fs::remove(it->first,ec);
			if (it->second) fs::rename(old,it->first,ec);
		}
		return e.what();
	}
}

// Borra lo que quedo de la actualizacion anterior; lo que todavia este en uso queda para la proxima.
inline void CleanOld(const std::filesystem::path &root) {
	namespace fs = std::filesystem;
	std::error_code ec;
	std::vector<fs::path> old;
	for (fs::recursive_directory_iterator it(root,fs::directory_options::skip_permission_denied,ec), end; !ec && it!=end; it.increment(ec))
		if (it->path().extension()==OLD_SUFFIX) old.push_back(it->path());
	for (const fs::path &p : old) fs::remove(p,ec);
}

}
#endif
