# argparse

Parser argumen baris perintah (CLI) satu file untuk bahasa pemrograman C+.

## Instalasi

```sh
cplus install argparse

Atau jalankan langsung dari source dengan menaruh argparse.cp di folder modules/ proyekmu.
Pemakaian
import "argparse"

let p = argparse.create("Demo CLI sederhana")
argparse.add(p, "--host", {"short": "-H", "default": "127.0.0.1", "help": "Alamat host"})
argparse.add(p, "--port", {"short": "-p", "type": "int", "required": true, "help": "Nomor port"})
argparse.add(p, "--verbose", {"short": "-v", "type": "bool", "help": "Tampilkan log detail"})

let res = argparse.parse(p)
print("Host:", res.values["--host"])
print("Port:", res.values["--port"])
print("Verbose:", res.values["--verbose"])
print("Args:", res.args)

Opsi add(p, name, opts)
 * type: "string" (default), "int", "float", atau "bool"
 * short: alias pendek, misalnya "-p"
 * default: nilai bawaan jika flag tidak diberikan
 * required: true untuk mewajibkan flag diisi
 * help: deskripsi singkat untuk tampilan -h / --help
Mendukung format --flag nilai, --flag=nilai, flag pendek -p, serta pemisah -- untuk argumen posisional.
Pengujian
bash tests/run.sh

Lisensi 
MIT
