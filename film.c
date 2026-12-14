#include "film.h" // заголовочный файл

// 1. ДОБАВЛЕНИЕ ФИЛЬМА
void dobavit_film(Film** nachalo_spiska) {
    // выделяем память под новый фильм
    Film* novyi_film = (Film*)malloc(sizeof(Film));
    if (novyi_film == NULL) {
        printf("Ошибка памяти!\n");
        return;
    }

    printf("Введите название фильма (без пробелов): ");
    scanf("%s", novyi_film->nazvanie); // Читаем строку

    printf("Введите жанр: ");
    scanf("%s", novyi_film->zhanr);

    printf("Введите год: ");
    scanf("%d", &novyi_film->god); // Для чисел нужен & адрес коробки, а массив символов это уже адрес

    printf("Введите рейтинг: ");
    scanf("%f", &novyi_film->reiting);

    novyi_film->next = NULL; // Пока это последний фильм, следующих нет

    // Если список пустой, новый фильм становится началом
    if (*nachalo_spiska == NULL) {
        *nachalo_spiska = novyi_film;
    } else {
        // Если список не пустой, идем в самый конец
        Film* tekushii = *nachalo_spiska;
        while (tekushii->next != NULL) {
            tekushii = tekushii->next; // Перепрыгиваем на следующий, стрелочка когда только известен адрес, а точка когда есть сам объект
        }
        tekushii->next = novyi_film; // Привязываем новый фильм в конец
    }
    printf("Фильм добавлен!\n");
}

// 2. ВЫВОД ВСЕХ ФИЛЬМОВ
void vyvesti_filmy(Film* nachalo_spiska) {
    if (nachalo_spiska == NULL) {
        printf("База пуста.\n");
        return;
    }
    Film* tekushii = nachalo_spiska;
    int schetchik = 1;
    printf("\n--- СПИСОК ФИЛЬМОВ ---\n");
    while (tekushii != NULL) {
        printf("%d. %s | Жанр: %s | Год: %d | Рейтинг: %.1f\n",
               schetchik, tekushii->nazvanie, tekushii->zhanr, tekushii->god, tekushii->reiting);
        tekushii = tekushii->next; // Идем к следующему
        schetchik++;
    }
    printf("----------------------\n");
}

// 3. ПОИСК ПО 2 ПАРАМЕТРАМ (по названию и по жанру)
void poisk_film(Film* nachalo_spiska) {
    if (nachalo_spiska == NULL) {
        printf("База пуста.\n");
        return;
    }

    int vybor;
    printf("Искать по: 1 - Названию, 2 - Жанру: ");
    scanf("%d", &vybor);

    char stroka_dlya_poiska[100];
    printf("Введите строку для поиска: ");
    scanf("%s", stroka_dlya_poiska);

    Film* tekushii = nachalo_spiska;
    int naideno = 0;

    while (tekushii != NULL) {
        int sovpadenie = 0;
        if (vybor == 1) {
            // strcmp сравнивает строки, 0 значит они равны
            if (strcmp(tekushii->nazvanie, stroka_dlya_poiska) == 0) sovpadenie = 1;
        } else if (vybor == 2) {
            if (strcmp(tekushii->zhanr, stroka_dlya_poiska) == 0) sovpadenie = 1;
        }

        if (sovpadenie) {
            printf("Найдено: %s | Жанр: %s | Год: %d | Рейтинг: %.1f\n",
                   tekushii->nazvanie, tekushii->zhanr, tekushii->god, tekushii->reiting);
            naideno = 1;
        }
        tekushii = tekushii->next;
    }
    if (!naideno) printf("Ничего не найдено.\n");
}

// 4. УДАЛЕНИЕ ФИЛЬМА (по названию)
void udalit_film(Film** nachalo_spiska) {
    if (*nachalo_spiska == NULL) {
        printf("База пуста.\n");
        return;
    }

    char udalyaemoe[100];
    printf("Введите название фильма для удаления: ");
    scanf("%s", udalyaemoe);

    Film* tekushii = *nachalo_spiska;
    Film* predydushii = NULL; // Нужен, чтобы "сшить" список после удаления

    while (tekushii != NULL) {
        if (strcmp(tekushii->nazvanie, udalyaemoe) == 0) {
            // Если удаляем первый элемент
            if (predydushii == NULL) {
                *nachalo_spiska = tekushii->next;
            } else {
                // Если удаляем из середины или конца, предыдущий перепрыгивает через удаляемый
                predydushii->next = tekushii->next;
            }
            free(tekushii); // Освобождаем память
            printf("Фильм удален!\n");
            return; // Выходим из функции
        }
        predydushii = tekushii; // Шагаем дальше
        tekushii = tekushii->next;
    }
    printf("Фильм с таким названием не найден.\n");
}
// 5. РЕДАКТИРОВАНИЕ
void redaktirovat_film(Film* nachalo_spiska) {
    if (nachalo_spiska == NULL) {
        printf("База пуста.\n");
        return;
    }

    char redaktiruemoe[100];
    printf("Введите название фильма для редактирования: ");
    scanf("%s", redaktiruemoe);

    Film* tekushii = nachalo_spiska;
    while (tekushii != NULL) {
        if (strcmp(tekushii->nazvanie, redaktiruemoe) == 0) {
            printf("Введите новое название: ");
            scanf("%s", tekushii->nazvanie);
            printf("Введите новый жанр: ");
            scanf("%s", tekushii->zhanr);
            printf("Введите новый год: ");
            scanf("%d", &tekushii->god);
            printf("Введите новый рейтинг: ");
            scanf("%f", &tekushii->reiting);
            printf("Данные обновлены!\n");
            return;
        }
        tekushii = tekushii->next;
    }
    printf("Фильм не найден.\n");
}

// 6. СОХРАНЕНИЕ В ФАЙЛ
void sohranit_v_fail(Film* nachalo_spiska) {
    FILE* fail = fopen("baza.txt", "w"); // "w" - режим записи (перезапишет файл)
    if (fail == NULL) {
        printf("Ошибка открытия файла для записи!\n");
        return;
    }

    Film* tekushii = nachalo_spiska;
    while (tekushii != NULL) {
        // Записываем данные через пробел
        fprintf(fail, "%s %s %d %f\n", tekushii->nazvanie, tekushii->zhanr, tekushii->god, tekushii->reiting);
        tekushii = tekushii->next;
    }
    fclose(fail);
    printf("Данные сохранены в файл.\n");
}

// 7. ЗАГРУЗКА ИЗ ФАЙЛА
void zagruzit_iz_faila(Film** nachalo_spiska) {
    FILE* fail = fopen("baza.txt", "r"); // "r" - режим чтения
    if (fail == NULL) {
        return; // Если файла нет, просто выходим (при первом запуске файла нет)
    }

    char vremennoe_nazvanie[100];
    char vremennyi_zhanr[50];
    int vremennyi_god;
    float vremennyi_reiting;

    // fscanf возвращает количество успешно прочитанных элементов (тут их 4)
    while (fscanf(fail, "%s %s %d %f", vremennoe_nazvanie, vremennyi_zhanr, &vremennyi_god, &vremennyi_reiting) == 4) {
        // Создаем фильм вручную (так как dobavit_film спрашивает ввод с клавиатуры)
        Film* novyi_film = (Film*)malloc(sizeof(Film));
        strcpy(novyi_film->nazvanie, vremennoe_nazvanie); // strcpy копирует строку
        strcpy(novyi_film->zhanr, vremennyi_zhanr);
        novyi_film->god = vremennyi_god;
        novyi_film->reiting = vremennyi_reiting;
        novyi_film->next = NULL;

        if (*nachalo_spiska == NULL) {
            *nachalo_spiska = novyi_film;
        } else {
            Film* tekushii = *nachalo_spiska;
            while (tekushii->next != NULL) {
                tekushii = tekushii->next;
            }
            tekushii->next = novyi_film;
        }
    }
    fclose(fail);
}
