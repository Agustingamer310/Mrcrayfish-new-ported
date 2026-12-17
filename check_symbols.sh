#!/bin/sh
# Comprueba que tu libminecraftpe.so exporta todos los simbolos que usa el mod.
# Uso: ./scripts/check_symbols.sh /ruta/a/libminecraftpe.so
LIB="${1:?uso: $0 libminecraftpe.so}"
MAIN="$(dirname "$0")/../jni/main.cpp"
TMP="$(mktemp)"
readelf --dyn-syms -W "$LIB" | awk '{print $8}' | sort -u > "$TMP"
FAIL=0
for s in $(grep -oE '#define SYM_[A-Z0-9_]+ +"[^"]+"' "$MAIN" | sed -E 's/.*"([^"]+)"/\1/'); do
  if grep -qx "$s" "$TMP"; then echo "OK      $s"; else echo "FALTA   $s"; FAIL=1; fi
done
rm -f "$TMP"
exit $FAIL
