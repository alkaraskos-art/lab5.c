CC = gcc
CFLAGS = -Wall -Wextra

all:
	$(CC) main.c product.c -o obi_shop $(CFLAGS)

clean:
	rm -f obi_shop
