cflags = -Wall -Werror -std=c99 -O2 -c
dflags = -Wall -Werror -std=c99 -g
source = $(wildcard *.c)
objs = $(source:.c=.o)
output = ../../../lib/libHashQ.a

build :
	gcc $(cflags) $(source)
	ar rcs $(output) $(objs)
	@echo "Compilo Exitosamente!!!"