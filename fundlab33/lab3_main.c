#include "lab3.h"

int main() {
    LinkedList list = create_list();
    SnapStack snapshot_stack;
    size_t modification_counter = 0;
    
    errorCode init_result = snap_init(&snapshot_stack);
    if (init_result != NO_ERRORS) {
        printf("Ошибка Undo.\n");
        return 1;
    }
    char command_buffer[128];
    printf("Введите путь к входному файлу (или нажмите Enter для пустого списка): ");
    if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
        printf("Ошибка чтения ввода.\n");
        return 1;
    }
    command_buffer[strcspn(command_buffer, "\r\n")] = '\0';
    if (strlen(command_buffer) > 0) {
        errorCode load_result = load_from_file(command_buffer, &list);
        if (load_result != NO_ERRORS) {
            printf("Не удалось загрузить данные из файла. Пустой список.\n");
        } else {
            printf("Данные успешно загружены из файла.\n");
            print_all(&list);
        }
    } else {
        printf("Пустой список.\n");
    }
    errorCode push_result = snap_push(&snapshot_stack, &list);
    if (push_result != NO_ERRORS) {
        printf("Ошибка Undo.\n");
        return 1;
    }
    modification_counter = 0;
    while (1) {
        printf("=================================================\n");
        printf("\nВыберите команду:\n");
        printf("1 - Показать всех жителей\n");
        printf("2 - Поиск по ID\n");
        printf("3 - Поиск по фамилии\n");
        printf("4 - Добавить нового жителя\n");
        printf("5 - Удалить жителя по ID\n");
        printf("6 - Изменить данные жителя по ID\n");
        printf("7 - Сохранить данные в файл\n");
        printf("8 - Отменить последние N/2 модификаций (Undo)\n");
        printf("9 - Очистить список\n");
        printf("0 - Выход из программы\n");
        printf("=================================================\n");
        
        if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
            printf("Ошибка чтения команды.\n");
            break;
        }
        int command_number = atoi(command_buffer);
        if (command_number == 0) {
            printf("Завершение работы программы.\n");
            break;
        }
        switch (command_number) {
            case 1: {
                print_all(&list);
                break;
            }
            case 2: {
                printf("Введите ID для поиска: ");
                if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
                    printf("Ошибка чтения ввода.\n");
                    break;
                }
                int search_id = atoi(command_buffer);
                find_by_id(&list, search_id);
                break;
            }  
            case 3: {
                printf("Введите фамилию для поиска: ");
                if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
                    printf("Ошибка чтения ввода.\n");
                    break;
                }
                command_buffer[strcspn(command_buffer, "\r\n")] = '\0';
                find_by_surname(&list, command_buffer);
                break;
            }
            case 4: {
                Liver new_liver;
                printf("Добавление нового жителя:\n");                
                errorCode read_result = read_liver_from_input(&new_liver, &list, 1);
                if (read_result != NO_ERRORS) {
                    printf("Добавление отменено из-за ошибок ввода данных.\n");
                    continue;
                }
                insert_by_age(&list, new_liver);
                errorCode snapshot_result = snap_push(&snapshot_stack, &list);
                if (snapshot_result != NO_ERRORS) {
                    printf("Ошибка Undo.\n");
                }
                modification_counter++;
                printf("Новый житель успешно добавлен в список.\n");
                break;
            } 
            case 5: {
                printf("Введите ID жителя для удаления: ");
                if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
                    printf("Ошибка чтения ввода.\n");
                    break;
                }
                int delete_id = atoi(command_buffer);
                Node *current_node = list.head;
                size_t node_index = 0;
                int node_found = 0;
                
                while (current_node != NULL) {
                    if (current_node->data.id == delete_id) {
                        node_found = 1;
                        break;
                    }
                    current_node = current_node->next;
                    node_index++;
                }
                if (!node_found) {
                    printf("Житель с ID=%d не найден в списке.\n", delete_id);
                    continue;
                }
                delete_at_list(&list, node_index);
                errorCode snapshot_result = snap_push(&snapshot_stack, &list);
                if (snapshot_result != NO_ERRORS) {
                    printf("Ошибка Undo.\n");
                }
                modification_counter++;
                printf("Житель с ID=%d успешно удален из списка.\n", delete_id);
                break;
            } 
            case 6: {
                printf("Введите ID жителя для изменения: ");
                if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
                    printf("Ошибка чтения ввода.\n");
                    break;
                }
                int edit_id = atoi(command_buffer);
                Node *current_node = list.head;
                size_t node_index = 0;
                int node_found = 0;
                
                while (current_node != NULL) {
                    if (current_node->data.id == edit_id) {
                        node_found = 1;
                        break;
                    }
                    current_node = current_node->next;
                    node_index++;
                }
                if (!node_found) {
                    printf("Житель с ID=%d не найден в списке.\n", edit_id);
                    continue;
                }
                printf("Текущие данные жителя:\n");
                print_liver(&current_node->data);
                printf("\n");
                Liver updated_liver = current_node->data;
                char input_buffer[MAX_STR];
                printf("Введите новые данные (оставьте поле пустым для сохранения текущего значения):\n");
                printf("ID (текущее: %d): ", updated_liver.id);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    int new_id;
                    errorCode id_result = convertToInt(input_buffer, &new_id);
                    if (id_result != NO_ERRORS || new_id < 0) {
                        printf("Неверный формат ID.\n");
                        continue;
                    }
                    if (new_id != updated_liver.id && !id_unique(&list, new_id)) {
                        printf("ID %d уже существует в списке.\n", new_id);
                        continue;
                    }
                    updated_liver.id = new_id;
                }
                printf("Фамилия (текущая: %s): ", updated_liver.surname);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
                    if (!is_alpha_latin(input_buffer)) {
                        printf("Фамилия содержит недопустимые символы.\n");
                        continue;
                    }
                    strncpy(updated_liver.surname, input_buffer, MAX_STR - 1);
                    updated_liver.surname[MAX_STR - 1] = '\0';
                }
                printf("Имя (текущее: %s): ", updated_liver.name);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
                    if (!is_alpha_latin(input_buffer)) {
                        printf("Имя содержит недопустимые символы.\n");
                        continue;
                    }
                    strncpy(updated_liver.name, input_buffer, MAX_STR - 1);
                    updated_liver.name[MAX_STR - 1] = '\0';
                }
                printf("Отчество (текущее: %s): ", updated_liver.patronymic);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
                    if (!is_alpha_latin_or_empty(input_buffer)) {
                        printf("Отчество содержит недопустимые символы.\n");
                        continue;
                    }
                    strncpy(updated_liver.patronymic, input_buffer, MAX_STR - 1);
                    updated_liver.patronymic[MAX_STR - 1] = '\0';
                }
                printf("Дата рождения (текущая: %02d.%02d.%04d): ", 
                    updated_liver.day, updated_liver.month, updated_liver.year);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    int day, month, year;
                    int date_fields_read = sscanf(input_buffer, "%d %d %d", &day, &month, &year);
                    if (date_fields_read != 3 || !valid_date(day, month, year)) {
                        printf("Неверный формат или некорректная дата.\n");
                        continue;
                    }
                    updated_liver.day = day;
                    updated_liver.month = month;
                    updated_liver.year = year;
                }
                printf("Пол (текущий: %c): ", updated_liver.gender);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    char gender_char;
                    int gender_fields_read = sscanf(input_buffer, " %c", &gender_char);
                    if (gender_fields_read != 1 || !valid_gender(gender_char)) {
                        printf("Пол должен быть 'M' или 'W'.\n");
                        continue;
                    }
                    updated_liver.gender = gender_char;
                }
                printf("Доход (текущий: %.2f): ", updated_liver.income);
                if (fgets(input_buffer, sizeof(input_buffer), stdin) && input_buffer[0] != '\n') {
                    double income_value;
                    errorCode income_result = convertToDouble(input_buffer, &income_value);
                    if (income_result != NO_ERRORS || income_value < 0.0) {
                        printf("Неверный формат дохода.\n");
                        continue;
                    }
                    updated_liver.income = income_value;
                }
                errorCode delete_result = delete_at_list(&list, node_index);
                if (delete_result != NO_ERRORS) {
                    printf("Ошибка при удалении старой записи.\n");
                    continue;
                }
                
                insert_by_age(&list, updated_liver);
                
                errorCode snapshot_result = snap_push(&snapshot_stack, &list);
                if (snapshot_result != NO_ERRORS) {
                    printf("Ошибка сохранения состояния после изменения\n");
                }
                
                modification_counter++;
                printf("Данные жителя с ID=%d успешно обновлены.\n", edit_id);
                break;
            }
                
            case 7: {
                printf("Введите путь для сохранения файла: ");
                if (!fgets(command_buffer, sizeof(command_buffer), stdin)) {
                    printf("Ошибка чтения ввода\n");
                    break;
                }
                command_buffer[strcspn(command_buffer, "\r\n")] = '\0';
                int save_result = save_to_file(command_buffer, &list);
                if (save_result) {
                    printf("Данные успешно сохранены в файл '%s'\n", command_buffer);
                } else {
                    printf("Ошибка при сохранении данных в файл '%s'\n", command_buffer);
                }
                break;
            }  
            case 8: {
                if (modification_counter == 0) {
                    printf("Модификаций не было - нечего откатывать.\n");
                    continue;
                }
                size_t undo_count = modification_counter / 2;
                if (undo_count == 0) {
                    printf("N/2 = 0 - нечего откатывать.\n");
                    modification_counter = 0;
                    continue;
                }
                printf("Выполняется откат последних %zu модификаций...\n", undo_count);
                for (size_t i = 0; i < undo_count; ++i) {
                    if (snapshot_stack.size > 1) {
                        snap_pop(&snapshot_stack);
                    } else {
                        snap_pop(&snapshot_stack);
                        break;
                    }
                }
                delete_list(&list);
                if (snapshot_stack.size > 0) {
                    LinkedList restored_list = snap_top(&snapshot_stack);
                    list = restored_list;
                } else {
                    list = create_list();
                }
                modification_counter = 0;
                printf("Откат успешно выполнен. Текущее количество записей: %zu\n", list.size);
                break;
            } 
            case 9: {
                erase_list(&list);
                errorCode snapshot_result = snap_push(&snapshot_stack, &list);
                if (snapshot_result != NO_ERRORS) {
                    printf("Ошибка сохранения состояния после очистки\n");
                }
                
                modification_counter++;
                printf("Список успешно очищен.\n");
                break;
            }
            default: {
                printf("Неизвестная команда.\n");
                break;
            }
        }
    }
    delete_list(&list);
    snap_free(&snapshot_stack);
    printf("Программа завершена.\n");
    return 0;
}