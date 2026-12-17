mkdir -p ./bin

clear
clear
clear
rm ./bin/out
clang++ -std=c++20 -fsanitize=address -O3 -Wall -Werror -I./include -I/opt/homebrew/include ./src/*.c++ -L/opt/homebrew/lib -lSDL3 -o ./bin/out
./bin/out


