/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   EcoLab1
 * </сводка>
 *
 * <описание>
 *   Данный исходный файл является точкой входа
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */


/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoFileSystemManagement1.h"
#include "IdEcoLab1.h"

#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorD.h"
#include "IdEcoCalculatorE.h"

/* Other */
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h>

int32_t compare(const void* a, const void* b) {
    int32_t int_a = *((const int32_t*)a);
    int32_t int_b = *((const int32_t*)b);
    return (int_a > int_b) - (int_a < int_b);
}

/*
 *
 * <summary>
 *   Interface availability test with math operations
 * </summary>
 *
 */
void testInterfaces(IEcoLab1* pIEcoLab1) {
    IEcoLab1* pLab1 = 0;
    IEcoCalculatorX* pCalcX = 0;
    IEcoCalculatorX* pCalcX2 = 0;
    IEcoCalculatorY* pCalcY = 0;
    IEcoCalculatorY* pCalcY2 = 0;
    IEcoUnknown* pUnknown = 0;
    IEcoUnknown* pUnknown2 = 0;

    printf("\n+-------------------------------+\n");
    printf("|      INTERFACE TEST START     |\n");
    printf("+-------------------------------+\n");

    // === Get interfaces directly from IEcoLab1 ===
    if (pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorX, (void**)&pCalcX) == 0 && pCalcX) {
        printf("--> {IEcoCalculatorX} available via <<IEcoLab1>>\n");
    }

    if (pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoCalculatorY, (void**)&pCalcY) == 0 && pCalcY) {
        printf("--> {IEcoCalculatorY} available via <<IEcoLab1>>\n");
    }

    if (pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoUnknown, (void**)&pUnknown) == 0 && pUnknown) {
        printf("--> {IEcoUnknown} available via <<IEcoLab1>>\n");
    }

    // === Get interfaces via IEcoCalculatorX ===
    if (pCalcX) {
        if (pCalcX->pVTbl->QueryInterface(pCalcX, &IID_IEcoUnknown, (void**)&pUnknown2) == 0 && pUnknown2) {
            printf("    --> {IEcoUnknown} available via <<IEcoCalculatorX>>\n");
            pUnknown2->pVTbl->Release(pUnknown2);
        }

        if (pCalcX->pVTbl->QueryInterface(pCalcX, &IID_IEcoCalculatorY, (void**)&pCalcY2) == 0 && pCalcY2) {
            printf("    --> {IEcoCalculatorY} available via <<IEcoCalculatorX>>\n");
            pCalcY2->pVTbl->Release(pCalcY2);
        }

        if (pCalcX->pVTbl->QueryInterface(pCalcX, &IID_IEcoLab1, (void**)&pLab1) == 0 && pLab1) {
            printf("    --> {IEcoLab1} available via <<IEcoCalculatorX>>\n");
            pLab1->pVTbl->Release(pLab1);
        }
    }

    // === Get interfaces via IEcoCalculatorY ===
    if (pCalcY) {
        if (pCalcY->pVTbl->QueryInterface(pCalcY, &IID_IEcoUnknown, (void**)&pUnknown2) == 0 && pUnknown2) {
            printf("    --> {IEcoUnknown} available via <<IEcoCalculatorY>>\n");
            pUnknown2->pVTbl->Release(pUnknown2);
        }

        if (pCalcY->pVTbl->QueryInterface(pCalcY, &IID_IEcoCalculatorX, (void**)&pCalcX2) == 0 && pCalcX2) {
            printf("    --> {IEcoCalculatorX} available via <<IEcoCalculatorY>>\n");
            pCalcX2->pVTbl->Release(pCalcX2);
        }

        if (pCalcY->pVTbl->QueryInterface(pCalcY, &IID_IEcoLab1, (void**)&pLab1) == 0 && pLab1) {
            printf("    --> {IEcoLab1} available via <<IEcoCalculatorY>>\n");
            pLab1->pVTbl->Release(pLab1);
        }
    }

    // === Get interfaces via IEcoUnknown ===
    if (pUnknown) {
        if (pUnknown->pVTbl->QueryInterface(pUnknown, &IID_IEcoLab1, (void**)&pLab1) == 0 && pLab1) {
            printf("    --> {IEcoLab1} available via <<IEcoUnknown>>\n");
            pLab1->pVTbl->Release(pLab1);
        }

        if (pUnknown->pVTbl->QueryInterface(pUnknown, &IID_IEcoCalculatorX, (void**)&pCalcX2) == 0 && pCalcX2) {
            printf("    --> {IEcoCalculatorX} available via <<IEcoUnknown>>\n");
            pCalcX2->pVTbl->Release(pCalcX2);
        }

        if (pUnknown->pVTbl->QueryInterface(pUnknown, &IID_IEcoCalculatorY, (void**)&pCalcY2) == 0 && pCalcY2) {
            printf("    --> {IEcoCalculatorY} available via <<IEcoUnknown>>\n");
            pCalcY2->pVTbl->Release(pCalcY2);
        }
    }

    // === Math operations at the end ===
    printf("\n+-------------------------------+\n");
    printf("|        MATH OPERATIONS        |\n");
    printf("+-------------------------------+\n");

    if (pCalcX) {
        printf("X: 25 + 25 = %d <<<|>>> 50 - 25 = %d\n",
               pCalcX->pVTbl->Addition(pCalcX, 25, 25),
               pCalcX->pVTbl->Subtraction(pCalcX, 50, 25));
    }

    if (pCalcY) {
        printf("Y: 10 * 10 = %d <<<|>>> 100 / 10 = %d\n",
               pCalcY->pVTbl->Multiplication(pCalcY, 10, 10),
               pCalcY->pVTbl->Division(pCalcY, 100, 10));
    }

    // === Release main interfaces ===
    if (pCalcX) pCalcX->pVTbl->Release(pCalcX);
    if (pCalcY) pCalcY->pVTbl->Release(pCalcY);
    if (pUnknown) pUnknown->pVTbl->Release(pUnknown);
}


/*
 *
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Функция EcoMain - точка входа
 * </описание>
 *
 */
int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    /* Указатель на системный интерфейс */
    IEcoSystem1* pISys = 0;
    /* Указатель на интерфейс работы с системной интерфейсной шиной */
    IEcoInterfaceBus1* pIBus = 0;
    /* Указатель на интерфейс работы с памятью */
    IEcoMemoryAllocator1* pIMem = 0;
    /* Указатель на тестируемый интерфейс */
    IEcoLab1* pIEcoLab1 = 0;

    /* Проверка и создание системного интрефейса */
    if (pISys == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void **)&pISys);
        if (result != 0 && pISys == 0) {
        /* Освобождение системного интерфейса в случае ошибки */
            goto Release;
        }
    }

    /* Получение интерфейса для работы с интерфейсной шиной */
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result != 0 || pIBus == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

#ifdef ECO_LIB
    /* Регистрация статического компонента для работы со списком */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoLab1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_1F5DF16EE1BF43B999A434ED38FE8F3A);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorA, (IEcoUnknown*)GetIEcoComponentFactoryPtr_4828F6552E4540E78121EBD220DC360E);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorB, (IEcoUnknown*)GetIEcoComponentFactoryPtr_AE202E543CE54550899603BD70C62565);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorD, (IEcoUnknown*)GetIEcoComponentFactoryPtr_3A8E44677E82475CB4A3719ED8397E61);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoCalculatorE, (IEcoUnknown*)GetIEcoComponentFactoryPtr_872FEF1DE3314B87AD44D1E7C232C2F0);
    if (result != 0 ) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
#endif
    
    /* Получение интерфейса управления памятью */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryAllocator1, (void**) &pIMem);

    /* Проверка */
    if (result != 0 || pIMem == 0) {
        /* Освобождение системного интерфейса в случае ошибки */
        goto Release;
    }

    /* Получение тестируемого интерфейса */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0, &IID_IEcoLab1, (void**) &pIEcoLab1);
    if (result != 0 || pIEcoLab1 == 0) {
        /* Освобождение интерфейсов в случае ошибки */
        goto Release;
    }

    /* Запуск тестов */
    testInterfaces(pIEcoLab1);

Release:

    /* Освобождение интерфейса для работы с интерфейсной шиной */
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }

    /* Освобождение интерфейса работы с памятью */
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }

    /* Освобождение тестируемого интерфейса */
    if (pIEcoLab1 != 0) {
        pIEcoLab1->pVTbl->Release(pIEcoLab1);
    }


    /* Освобождение системного интерфейса */
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }

    return result;
}

