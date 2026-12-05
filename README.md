# pragmaticprogrammer
example source for the pragramtic programmer 
branch1 merge addition

## Client Setup
Make: (in build folder): "cmake ..", "make"

Compile Main.c (in openapi folder): "gcc main.c -o main -Igenerated-client/include -Lgenerated-client/build -lswagger_petstore -Wl,-rpath='$ORIGIN/generated-client/build'"

Compile UI code (in ui folder): "gcc -shared -fPIC ../openapi/libPets.c -o ../openapi/libpets.so -I../openapi/generated-client/include -L../openapi/generated-client/build -lswagger_petstore -Wl,-rpath,'$ORIGIN/generated-client/build'"
