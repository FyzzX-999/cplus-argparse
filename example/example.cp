import "../argparse.cp"

let p = argparse.create("Contoh pemakaian argparse")
argparse.add(p, "--host", {"short": "-H", "default": "127.0.0.1", "help": "Alamat host"})
argparse.add(p, "--port", {"short": "-p", "type": "int", "required": true, "help": "Nomor port"})
argparse.add(p, "--verbose", {"short": "-v", "type": "bool", "help": "Aktifkan log detail"})

let res = argparse.parse(p)
print("Host:", res.values["--host"])
print("Port:", res.values["--port"])
print("Verbose:", res.values["--verbose"])
print("Args:", res.args)
