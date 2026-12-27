#t -std=c++17 -g -Wall -fsanitize=address,undefined -D_GLIBCXX_ASSERTIONS

g++ main.cpp util/*.cpp pieces/*.cpp core/*.cpp -o main.out -O3 && echo "done" &&time ./main.out