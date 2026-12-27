#!/bin/sh
set -eu
runner=$1
tmp=$(mktemp -d obj/scenes.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
scene=$tmp/input.cub
count=0

reject() {
    status=0
    "$runner" "$scene" > /dev/null 2>"$tmp/error" || status=$?
    if [ "$status" -ne 1 ] || [ "$(head -n 1 "$tmp/error")" != Error ] ||
        ! grep -Fq "$1" "$tmp/error"; then
        echo "Expected rejection for $1" >&2
        cat "$tmp/error" >&2
        exit 1
    fi
    count=$((count + 1))
}

sed 's/^F .*/F 256,0,1/' maps/compass.cub > "$scene"
reject 'Invalid color'
sed 's/^C .*/C 0,,1/' maps/compass.cub > "$scene"
reject 'Invalid color'
sed 's/^C .*/F 0,0,0/' maps/compass.cub > "$scene"
reject 'Duplicate color'
sed 's/^WE /NO /' maps/compass.cub > "$scene"
reject 'Duplicate texture'
sed 's/10N01/10001/' maps/compass.cub > "$scene"
reject 'Missing player'
sed 's/10N01/1EN01/' maps/compass.cub > "$scene"
reject 'Multiple player'
sed 's/10N01/10N 1/' maps/compass.cub > "$scene"
reject 'Map is open'
sed 's/10N01/10N/' maps/compass.cub > "$scene"
reject 'Map is open'
sed 's/10N01/10NX1/' maps/compass.cub > "$scene"
reject 'Invalid map character'
sed 's/^10001$//' maps/compass.cub > "$scene"
reject 'Empty map row'
cp maps/compass.cub "$scene"
printf '\000' >> "$scene"
reject 'Cannot read scene'

sed "s|^EA .*|EA $tmp/test.xpm|" maps/compass.cub > "$scene"
reject 'Invalid XPM'
for row in 'xy' 'zzzz' 'xyzz'; do
    printf '"2 1 1 2",\n"xy c #ffffff",\n"%s"\n' "$row" > "$tmp/test.xpm"
    reject 'Invalid XPM'
done
printf '"1 1 2 1",\n"a c #000000",\n"a c #ffffff",\n"a"\n' > "$tmp/test.xpm"
reject 'Invalid XPM'
printf '"1 1 1 1",\n"a c #xyz",\n"a"\n' > "$tmp/test.xpm"
reject 'Invalid XPM'
printf '"2 1 2 2",\n"xy c #000000",\n"xa c #ffffff",\n"xyxa"\n' > "$tmp/test.xpm"
"$runner" "$scene" > /dev/null
echo "Passed $count invalid inputs and a two-character palette"
