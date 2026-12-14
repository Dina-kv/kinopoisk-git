//массив - набор идущих друг за другом ячеек памяти
//пременная - указатель на 1 ячейку

#ifndef FILM_H
#define FILM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//структура фильм
typedef struct Film {
    char nazvanie[100];
    char zhanr[50];
    int god;
    float reiting;
    struct Film* next;   //указатель на следующий фильм в списке (связующее звено)
} Film;

//функции, которые будут в film.c
void dobavit_film(Film** nachalo_spiska); // ** значит, мы будем менять сам указатель на начало списка
void vyvesti_filmy(Film* nachalo_spiska);
void poisk_film(Film* nachalo_spiska);
void udalit_film(Film** nachalo_spiska);
void redaktirovat_film(Film* nachalo_spiska);
void sohranit_v_fail(Film* nachalo_spiska);
void zagruzit_iz_faila(Film** nachalo_spiska);

#endif
