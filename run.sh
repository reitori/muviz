#!/bin/bash                                     
export LD_LIBRARY_PATH=/home/jsmith/corryvreckan/build/src/core:/home/jsmith/corryvreckan/build/src/objects:/home/jsmith/corryvreckan/build/3rdparty/GeneralBrokenLines:$LD_LIBRARY_PATH
exec ./bin/main "$@"

chmod +x run.sh
./run.sh -c configs/bella_quad_stack.json