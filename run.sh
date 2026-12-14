mkdir -p ./bin

clear
clear
clear
clang++ ./src/main.c++ -Wall -Wextra -Werror -std=c++23 -o ./bin/out -lSDL3
./bin/out
