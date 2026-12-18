# argparse.cp
import "text"

fn create(desc = "") {
  return {
    "desc": desc,
    "specs": [],
    "flags": {}   # mapping short/long flag -> spec
  }
}

# opts:
#   "type": "string" | "int" | "float" | "bool"  (default "string")
#   "short": "-p"                                (optional)
#   "default": default value                     (optional)
#   "required": true | false                     (optional)
#   "help": "short description"                  (optional)
fn add(p, name, opts = {}) {
  let spec = {
    "name": name,
    "short": opts["short"],
    "type": opts["type"] or "string",
    "default": opts["default"],
    "required": opts["required"] or false,
    "help": opts["help"] or ""
  }
  push(p.specs, spec)
  p.flags[name] = spec
  if spec.short != nil and spec.short != "" {
    p.flags[spec.short] = spec
  }
}

fn find_spec(p, name) {
  return p.flags[name]
}

fn usage(p) {
  if p.desc != "" {
    print(p.desc)
  }
  print("Options:")
  for s in p.specs {
    let label = s.name
    if s.short != nil and s.short != "" {
      label = s.short + ", " + label
    }
    if s.type != "bool" {
      label = label + " <" + s.type + ">"
    }
    let note = s.help
    if s.required {
      if note != "" { note = note + " " }
      note = note + "[required]"
    }
    print("  " + label + "\t" + note)
  }
  print("  -h, --help\tShow this help message")
}

fn convert_value(flag_name, spec, raw) {
  if spec.type == "int" {
    let v = int(raw)
    if v == nil {
      print("Error: " + flag_name + " requires an integer, not '" + raw + "'")
      exit(1)
    }
    return v
  } else if spec.type == "float" {
    let v = float(raw)
    if v == nil {
      print("Error: " + flag_name + " requires a float, not '" + raw + "'")
      exit(1)
    }
    return v
  }
  return raw
}

fn parse(p) {
  let values = {}
  let seen = {}
  let positional = []

  # fill in default values first
  for s in p.specs {
    if s.type == "bool" {
      values[s.name] = s.default or false
    } else {
      values[s.name] = s.default
    }
  }

  let i = 0
  while i < argc() {
    let a = arg(i)

    if a == "-h" or a == "--help" {
      usage(p)
      exit(0)
    }

    if a == "--" {
      i += 1
      while i < argc() {
        push(positional, arg(i))
        i += 1
      }
      break
    }

    # support the --flag=value format
    let eq = text.index_of(a, "=")
    let flag_name = a
    let has_inline = false
    let inline_val = ""
    if eq > 0 and text.starts_with(a, "-") {
      flag_name = substr(a, 0, eq)
      inline_val = substr(a, eq + 1, len(a) - eq - 1)
      has_inline = true
    }

    let spec = find_spec(p, flag_name)
    if spec != nil {
      seen[spec.name] = true
      if spec.type == "bool" {
        if has_inline {
          print("Error: bool flag " + flag_name + " does not accept a value")
          exit(1)
        }
        values[spec.name] = true
      } else {
        let raw = ""
        if has_inline {
          raw = inline_val
        } else {
          if i + 1 >= argc() {
            print("Error: " + flag_name + " requires a value")
            exit(1)
          }
          i += 1
          raw = arg(i)
        }
        values[spec.name] = convert_value(flag_name, spec, raw)
      }
    } else if text.starts_with(a, "--") or (text.starts_with(a, "-") and len(a) > 1) {
      print("Error: unknown flag: " + a)
      exit(1)
    } else {
      push(positional, a)
    }

    i += 1
  }

  # check required flags
  for s in p.specs {
    if s.required and not seen[s.name] and values[s.name] == nil {
      print("Error: required flag not provided: " + s.name)
      exit(1)
    }
  }

  return {"values": values, "args": positional}
}
