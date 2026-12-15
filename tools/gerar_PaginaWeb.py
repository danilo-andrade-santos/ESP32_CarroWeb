#!/usr/bin/env python3
"""
Gera o PaginaWeb.h (a página que fica na flash da ESP32) a partir da pasta site/.

Quem manda é o site/ (index.html, style.css, script.js). O PaginaWeb.h é só uma cópia
compacta em um único texto, porque a ESP32 entrega UM arquivo só.
Depois de mexer no site, rode na pasta do projeto:

    python3 tools/gerar_PaginaWeb.py
"""
import re
from pathlib import Path

raiz = Path(__file__).resolve().parent.parent
site = raiz / "site"


def compactar_css(css):
    css = re.sub(r"/\*.*?\*/", "", css, flags=re.S)       # tira comentários
    css = re.sub(r"\s+", " ", css)                        # espaços e quebras viram um espaço só
    css = re.sub(r"\s*([{}:;,])\s*", r"\1", css)          # tira espaço em volta de { } : ; ,
    return css.replace(";}", "}").strip()


def compactar_js(js):
    linhas = []
    for linha in js.splitlines():
        linha = linha.strip()
        if linha and not linha.startswith("//"):          # tira linhas vazias e comentários de linha inteira
            linhas.append(linha)
    return "\n".join(linhas)


html = (site / "index.html").read_text(encoding="utf-8")
css = compactar_css((site / "style.css").read_text(encoding="utf-8"))
js = compactar_js((site / "script.js").read_text(encoding="utf-8"))

html = re.sub(r"<!--.*?-->", "", html, flags=re.S)        # tira comentários do HTML
html = html.replace('<link rel="stylesheet" href="style.css">', "<style>\n" + css + "\n</style>")
html = html.replace('<script src="script.js"></script>', "<script>\n" + js + "\n</script>")
html = "\n".join(l.strip() for l in html.splitlines() if l.strip())

if ")rawliteral" in html:
    raise SystemExit("O site contém o texto )rawliteral, que quebraria o PaginaWeb.h")

saida = (
    "#pragma once\n"
    "#include <Arduino.h>\n"
    "\n"
    "// GERADO AUTOMATICAMENTE por tools/gerar_PaginaWeb.py a partir da pasta site/.\n"
    "// Nao edite este arquivo a mao: mexa no site/ e rode o gerador de novo.\n"
    'const char PAGINA_HTML[] PROGMEM = R"rawliteral(\n'
    + html
    + '\n)rawliteral";\n'
)

(raiz / "PaginaWeb.h").write_text(saida, encoding="utf-8")
print("PaginaWeb.h gerado: %d bytes" % len(saida.encode("utf-8")))
