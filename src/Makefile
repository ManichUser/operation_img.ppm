# src/Makefile

CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra
TARGET = ppmviewer
SRCS = main.c ppm_io.c ppm_operations.c
OBJS = $(SRCS:.c=.o)

# La règle par défaut : construire ppmviewer
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Règle générique pour la compilation des fichiers .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage : suppression des exécutables et des fichiers objets
.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)

# Commande pour tester la compilation: make
# Commande pour nettoyer: make clean