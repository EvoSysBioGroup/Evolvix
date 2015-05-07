python2.7 ../master/papageno.py --inputfile parser/expr_OP.g
make -j
pushd bin
./expr_parser example.txt
popd

