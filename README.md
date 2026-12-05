# pragmaticprogrammer
example source for the pragramtic programmer 
branch1 merge addition

## Client Setup
Make: (in build folder): "cmake ..", "make"

Compile Main.c (in openapi folder): "gcc main.c -o main -Igenerated-client/include -Lgenerated-client/build -lswagger_petstore -Wl,-rpath='$ORIGIN/generated-client/build'"

Compile UI code (in ui folder): "gcc -shared -fPIC ../openapi/libPets.c -o ../openapi/libpets.so -I../openapi/generated-client/include -L../openapi/generated-client/build -lswagger_petstore -Wl,-rpath,'$ORIGIN/generated-client/build'"

## Future Work
- Implementing pet properties such as categories and tags
- Better file organization
- More options as to what to pull from the DB to display on the client
- Incremental changes to the UI data as opposed to a full refresh every update
- Refresh button for manual full refresh
- Configuration file or settings menu for things like server address
- HTTPS
- Much more
