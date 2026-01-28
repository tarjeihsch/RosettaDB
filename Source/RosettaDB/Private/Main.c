#include "Database.h"
#include <stdlib.h>
#include <string.h>

typedef struct FClass
{
    UPROPERTY()
    int Variable;
} FClass;

int main()
{
    FClass* Aslak = (FClass*)malloc(sizeof(FClass));
    memset(Aslak, 0, sizeof(FClass));
    int a = offsetof(Aslak, sizeof(int));


}