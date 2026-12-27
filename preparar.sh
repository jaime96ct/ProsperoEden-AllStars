#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if [[ ! -d fuente ]]; then
  curl -fLSs --retry 3 https://codeload.github.com/heydemoura/ProsperoEden/tar.gz/refs/tags/v1.000.111 -o fuente.tgz
  echo '9ed4a2258e0cd8dad26aaad484e4dd5765628953df7e0d1f14f6e667e2ef78a4  fuente.tgz' | sha256sum -c -
  mkdir fuente
  tar xzf fuente.tgz --strip-components=1 -C fuente
fi
cd fuente
if [[ ! -f headless/allstars_switch.h ]]; then
  echo '82916c40342f092d3a1da289fe226e682a30f88b77329041a8a50d14459333bc  headless/main.cpp' | sha256sum -c -
  patch -p1 --dry-run < ../allstars.patch
  patch -p1 < ../allstars.patch
fi
sha256sum -c ../modificados.sha256
g++ -std=c++20 -Wall -Wextra -Werror -pthread -Iheadless ../prueba.cpp -o ../prueba
../prueba
if [[ ${1:-} == compilar ]]; then
  make release
fi
