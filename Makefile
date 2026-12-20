# Logiciel de traitement d'images — TP 5GI-SI
# Compilation : make        Lancement : ./traitimg        Nettoyage : make clean

CC      = gcc
CFLAGS  = -std=c11 -D_POSIX_C_SOURCE=200809L -O2 -Wall -Wextra
LDLIBS  = -lm

SRC = src/image.c src/algo.c src/main.c src/generer_images.c \
      src/lot1_histogramme.c src/lot2_arith_geometrie.c src/lot3_filtres.c \
      src/lot4_fourier_seuillage.c src/lot5_contours.c src/lot6_regions_morpho.c
OBJ = $(SRC:src/%.c=build/%.o)

traitimg: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDLIBS)

build/%.o: src/%.c src/image.h src/algo.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

images: traitimg
	./traitimg --generer-images images

test: traitimg
	./tests/tester_tout.sh

clean:
	rm -rf build traitimg

.PHONY: images test clean
