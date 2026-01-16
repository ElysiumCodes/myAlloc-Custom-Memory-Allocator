CC      = gcc

LIB     = libmy_allocator.a
LIB_OBJ = my_allocator.o
APP     = main

all: $(APP)

$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

my_allocator.o: my_allocator.c my_allocator.h
	$(CC) $(CFLAGS) -c my_allocator.c

$(APP): main.o $(LIB)
	$(CC) main.o -L. -lmy_allocator -o $(APP)

main.o: main.c my_allocator.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f *.o *.a $(APP)

