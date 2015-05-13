find ./source -name "*.cpp" | xargs enscript -q --filter="cat %s | tail -n +41" -fCourier8 -o - | ps2pdf - - | pdfjam -q --suffix nup --nup '2x1' --landscape --outfile source.pdf -- /dev/stdin -

find ./include -name "*.hpp" | xargs enscript -q --filter="cat %s | tail -n +41" -fCourier8 -o - | ps2pdf - - | pdfjam -q --suffix nup --nup '2x1' --landscape --outfile headers.pdf -- /dev/stdin -

find ./test -name "*.*pp" | xargs enscript -q --filter="cat %s | tail -n +41" -fCourier8 -o - | ps2pdf - - | pdfjam -q --suffix nup --nup '2x1' --landscape --outfile tests.pdf -- /dev/stdin -

