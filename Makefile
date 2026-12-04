theatre: main.c theatre.c theatre.h
gcc -Wall -Wextra -std=c99 -o theatre main.c theatre.c

clean:
rm -f theatre

run: theatre
./theatre