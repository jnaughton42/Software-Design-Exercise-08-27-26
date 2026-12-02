# pragmaticprogrammer
example source for the pragramtic programmer 
branch1 merge addition

## Client Setup
Make: (in build folder): "cmake ..", "make"

Compile (in openapi folder): "gcc main.c -o main -Igenerated-client/include -Lgenerated-client/build -lswagger_petstore -Wl,-rpath='$ORIGIN/generated-client/build'"
