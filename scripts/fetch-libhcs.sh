#!/bin/sh
set -eu
project_dir=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
destination="$project_dir/third_party/libhcs"
revision=0e1deeaca38617b7908b462747dbb80ae9f29d44
if [ ! -d "$destination/.git" ]; then
  git clone https://github.com/tiehuis/libhcs.git "$destination"
fi
if [ -n "$(git -C "$destination" status --porcelain)" ]; then
  echo 'Refusing to modify a dirty libhcs checkout' >&2
  exit 1
fi
git -C "$destination" checkout --detach "$revision"
test "$(git -C "$destination" rev-parse HEAD)" = "$revision"
