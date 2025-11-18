# --- Makefile pour le projet Centre Sportif (GTK2 / Glade 2.12.2) ---

# Nom de l'exécutable
EXEC = prog

# Fichiers source
SRC = main.c membre.c

# Fichiers headers
HEADERS = membre.h

# Fichier d'interface Glade
GLADE = projectc.glade

# Compilateur
CC = gcc

# Options GTK2 + Glade 2
CFLAGS = `pkg-config --cflags gtk+-2.0 libglade-2.0`
LIBS = `pkg-config --libs gtk+-2.0 libglade-2.0`

# Warnings et debug
CFLAGS += -Wall -Wextra -g

# Règle par défaut
all: $(EXEC)

# Compilation
$(EXEC): $(SRC) $(HEADERS) $(GLADE)
	$(CC) $(SRC) -o $(EXEC) $(CFLAGS) $(LIBS)

# Exécution
run: $(EXEC)
	./$(EXEC)

# Nettoyage
clean:
	rm -f $(EXEC)

# Rebuild complet
rebuild: clean all

# Installation des dépendances (optionnel)
deps:
	sudo apt update
	sudo apt install libgtk2.0-dev libglade2-dev

.PHONY: all run clean rebuild deps
