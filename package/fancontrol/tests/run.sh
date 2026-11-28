#!/bin/sh

set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
package_dir=$(dirname "$test_dir")
tmp_dir=$(mktemp -d)
trap 'rm -rf "$tmp_dir"' EXIT HUP INT TERM

cc -DFANCONTROL_TEST -o "$tmp_dir/test-normal" \
	"$test_dir/calculate_speed.c" "$package_dir/src/fancontrol.c"
"$tmp_dir/test-normal"

mkdir "$tmp_dir/inverted"
cp "$package_dir/src/fancontrol.c" "$tmp_dir/inverted/fancontrol.c"
patch -d "$tmp_dir/inverted" -p1 < "$package_dir/patches/100-bpi-r3-invert-speed.patch"
cc -DFANCONTROL_TEST -DFANCONTROL_EXPECT_INVERTED -o "$tmp_dir/test-inverted" \
	"$test_dir/calculate_speed.c" "$tmp_dir/inverted/fancontrol.c"
"$tmp_dir/test-inverted"

echo "Fan speed tests passed."
