#!/usr/bin/env bash
src=$1; dest=$2; stamp=$(date +%Y%m%d_%H%M%S); target="$dest/$(basename "$src")_backup_$stamp"
mkdir -p "$dest"; cp -a "$src" "$target"; echo "Backup created: $target"
