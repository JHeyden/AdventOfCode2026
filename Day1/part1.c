#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define LineLength 5

typedef struct {
    char id[LineLength];
    int nbr;
} data;

typedef struct {
    data *datas;
    size_t length;
    size_t capacity;
} dataList;

int list_append(dataList *list, data new_data){
    if(list->length == list->capacity){
        size_t new_capacity = list->capacity * 2;
        data *temp = realloc(list->datas, new_capacity * sizeof(data));
        if(temp == NULL){
            return -1; //Failed realloc
        }
        list->datas = temp;
        list->capacity = new_capacity;
    }
    list->datas[list->length] = new_data;
    list->length++;
    return 0;
}

int searchAndIncreaseList(dataList *list, char *new_id){
    for(size_t i=0; i < list->length; i++){
        if(strcmp(list->datas[i].id, new_id) == 0){
            list->datas[i].nbr++;
            return 1;
        }
    }
    return -1;
}

int main(){
    FILE  *fptr;

    fptr = fopen("input.txt","r");

    char line[LineLength];

    dataList list;
    list.capacity = 2;
    list.length = 0;
    list.datas = malloc(list.capacity * sizeof(data));


    if(fptr != NULL){
        while (fgets(line, LineLength, fptr)){
            if(searchAndIncreaseList(&list,line) == -1){
                data new_data;
                strcpy(new_data.id, line);
                new_data.nbr = 1;
                list_append(&list, new_data);
            }else{

            }


        }
    }else{
        printf("Unable to read file\n");
    }
    //int sum = 1;
    printf("list length: %zu",list.length);
    for(int i=0; i < 3; i++){
        int max = 0;
        char* max_id;
        for(size_t j = 0; j < list.length; j++){
            if(list.datas[j].nbr > max){
                max = list.datas[j].nbr;
                max_id = list.datas[j].id;
            }
        }
        printf("\nid: %s",max_id);
        for(size_t j = 0; j < list.length; j++){
            if(strcmp(list.datas[j].id,max_id) == 0){
                printf("found\n");
                list.datas[j].nbr = -1;
            }
        }
    }
    printf("sum: %d",657*310*629);
}
