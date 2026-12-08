import ctypes
import os
from flask import Flask, render_template, request, redirect

pasta = os.path.dirname(os.path.abspath(__file__))
if os.name == "nt":
    nome_lib = "lista.dll"
else:
    nome_lib = "liblista.so"
lib = ctypes.CDLL(os.path.join(pasta, nome_lib))

lib.criar_apresentacao.restype = ctypes.c_void_p
lib.destruir_apresentacao.argtypes = [ctypes.c_void_p]
for nome in ["esta_vazia", "remover_slide_atual", "avancar", "retroceder",
             "mover_para_frente", "mover_para_tras", "get_total", "get_posicao"]:
    getattr(lib, nome).argtypes = [ctypes.c_void_p]
lib.ir_para_posicao.argtypes = [ctypes.c_void_p, ctypes.c_int]
lib.adicionar_slide.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p]
lib.editar_slide_atual.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p]
for nome in ["get_titulo", "get_texto", "get_imagem"]:
    getattr(lib, nome).argtypes = [ctypes.c_void_p]
    getattr(lib, nome).restype = ctypes.c_char_p
lib.titulo_na_posicao.argtypes = [ctypes.c_void_p, ctypes.c_int]
lib.titulo_na_posicao.restype = ctypes.c_char_p

apres = lib.criar_apresentacao()
app = Flask(__name__)


def ler(funcao):
    return funcao(apres).decode("utf-8", "ignore")


def campo(nome):
    return request.form[nome].encode("utf-8")


@app.route("/")
def index():
    total = lib.get_total(apres)
    titulos = []
    for i in range(1, total + 1):
        titulos.append(lib.titulo_na_posicao(apres, i).decode("utf-8", "ignore"))
    return render_template("index.html", total=total, vazia=lib.esta_vazia(apres),
                           posicao=lib.get_posicao(apres),
                           titulos=titulos, titulo=ler(lib.get_titulo),
                           texto=ler(lib.get_texto), imagem=ler(lib.get_imagem))


@app.route("/adicionar", methods=["POST"])
def adicionar():
    lib.adicionar_slide(apres, campo("titulo"), campo("texto"), campo("imagem"))
    return redirect("/")


@app.route("/editar", methods=["POST"])
def editar():
    lib.editar_slide_atual(apres, campo("titulo"), campo("texto"), campo("imagem"))
    return redirect("/")


@app.route("/avancar", methods=["POST"])
def avancar():
    lib.avancar(apres)
    return redirect("/")


@app.route("/retroceder", methods=["POST"])
def retroceder():
    lib.retroceder(apres)
    return redirect("/")


@app.route("/ir/<int:pos>")
def ir_para(pos):
    lib.ir_para_posicao(apres, pos)
    return redirect("/")


@app.route("/mover_frente", methods=["POST"])
def mover_frente():
    lib.mover_para_frente(apres)
    return redirect("/")


@app.route("/mover_tras", methods=["POST"])
def mover_tras():
    lib.mover_para_tras(apres)
    return redirect("/")


@app.route("/remover", methods=["POST"])
def remover():
    lib.remover_slide_atual(apres)
    return redirect("/")


if __name__ == "__main__":
    app.run(debug=False)
