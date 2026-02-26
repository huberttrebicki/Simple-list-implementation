#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum Error {
    INDEX_OUT_OF_BOUNDS = 1,
};

typedef struct{
    int size;
    int index;
    int* data;
} List;

List* create(){
    List* list = malloc(sizeof(List));
    int* data = malloc(20 * sizeof(int));
    list->data = data;
    list->index = 0;
    list->size = 20;
    return list;
}

void destroy_list(List* list){
    free(list->data);
    free(list);
}

void add_element(List* list, int element){
    if (list->index == list->size){
        int new_size = (list->size * 2) * sizeof(int);
        list->data = realloc(list->data, new_size);
        list->size = new_size / sizeof(int);
    }
    *(list->data + list->index) = element;
    list->index++;
}

void remove_element(List* list, int element){
    for (int i = 0; i < list->index; i++){
        if (*(list->data + i) == element){
            for (int j = i; j < list->index - 1; j++){
                *(list->data + j) = *(list->data + j + 1);
            }
            list->index--;
            return;
        }
    }
}

void print_list(List* list){
    for (int i = 0; i < list->index; i++){
        printf("%d\n", *(list->data + i));
    }
}

int get_list_size(List* list){
    return list->size;
}

int get_element_at(List* list, int position, int* out){
    if (position < 0 || position >= list->size){
        return INDEX_OUT_OF_BOUNDS;
    }
    *out = *(list->data + position);
    return 0;
}

int set_element_at(List* list, int position, int element){
    if (position < 0 || position >= list->size){
        return INDEX_OUT_OF_BOUNDS;
    }
    *(list->data + position) = element;
    return 0;
}

int main(){
    List* list = create();
    add_element(list, 5);
    add_element(list, 7);
    add_element(list, 9);
    print_list(list);
    printf("%s\n", "=========================");
    int value, error;
    error = get_element_at(list, 2, &value);
    if (error == 1){
        printf("%s\n", "Given position is outside the list");
    }
    else {
        printf("%d\n", value);
    }
    printf("%s\n", "=========================");
    remove_element(list, 7);
    print_list(list);
    printf("%s\n", "=========================");

    error = 0;
    error = set_element_at(list, 1, 3);
    if (error == 1){
        printf("%s\n", "Given position is outside the list");
    }
    else {
        print_list(list);
    }
    destroy_list(list);
    return 0;
}
