#include "film.h"

int main() {
    Film* nachalo_spiska = NULL; // Изначально список пуст
    int punkt_menyu;

    // При запуске программы загружаем старые данные из файла
    zagruzit_iz_faila(&nachalo_spiska);

    // Бесконечный цикл для меню
    while (1) {
        printf("\n--- КИНОПОИСК ---\n");
// blabla
        printf("1. Вывести фильмы\n");
        printf("2. Добавить новый фильм\n");
        printf("3. Поиск фильма\n");
        printf("4. Удалить фильм\n");
        printf("5. Редактировать фильм\n");
        printf("6. Выйти и сохранить\n");
        printf("Введите номер: ");
        scanf("%d", &punkt_menyu); // Читаем выбор пользователя
//blabla
        // В зависимости от выбора вызываем нужную функцию
        switch (punkt_menyu) {
            case 1:
                vyvesti_filmy(nachalo_spiska);
                break;
            case 2:
                dobavit_film(&nachalo_spiska); // Передаем адрес указателя (&)
                break;
            case 3:
                poisk_film(nachalo_spiska);
                break;
            case 4:
                udalit_film(&nachalo_spiska);
                break;
            case 5:
                redaktirovat_film(nachalo_spiska);
                break;
            case 6:
                sohranit_v_fail(nachalo_spiska);
                printf("Выход из программы.\n");
                return 0; // Завершаем программу
            default:
                printf("Неверный ввод, попробуйте снова.\n");
        }
    }
    return 0;
}
