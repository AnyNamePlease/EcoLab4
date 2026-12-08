/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "IEcoSystem1.h"
#include "CEcoMemoryManager1Lab.h"


/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    /* Проверка и получение запрошенного интерфейса */
    if ( IsEqualUGUID(riid, &IID_IEcoMemoryManager1) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1) ) {
        *ppv = &pCMe->m_pVTblIMem;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoVirtualMemory1) ) {
        *ppv = &pCMe->m_pVTblIVirtual;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }

    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    atomicdecrement_int32_t(&pCMe->m_cRef);

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoMemoryManager1Lab_623E1838((IEcoMemoryManager1*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    BT_TAG* curr = 0;
    uint64_t reqSize = 0;
    uint64_t oldSize = 0;

    if (me == 0 || size == 0 || pCMe->m_pHeapBreak == 0) {
        return 0;
    }

    /* Нужный размер: payload + Header (8) + Footer (8), округлённый вверх до 16 */
    reqSize = ((uint64_t)size + 2 * sizeof(BT_TAG) + (BT_ALIGN - 1)) & ~(BT_ALIGN - 1);
    if (reqSize < BT_MIN_BLOCK) {
        reqSize = BT_MIN_BLOCK;
    }

    /* First Fit: идём от первого блока до эпилога (у эпилога размер == 0) */
    curr = (BT_TAG*)pCMe->m_pHeapBreak;
    while (BT_GET_SIZE(curr) != 0) {
        oldSize = BT_GET_SIZE(curr);
        if (!BT_IS_USED(curr) && oldSize >= reqSize) {
            uint64_t remSize = oldSize - reqSize;
            BT_TAG* rem = 0;

            if (remSize >= BT_MIN_BLOCK) {
                /* Разбиваем блок на занятый и свободный остаток */
                *curr = BT_PACK(reqSize, 1);
                *BT_FOOTER(curr) = BT_PACK(reqSize, 1);

                rem = BT_NEXT_HDR(curr);
                *rem = BT_PACK(remSize, 0);
                *BT_FOOTER(rem) = BT_PACK(remSize, 0);

                pCMe->m_iAllocSize += (uint32_t)reqSize;
            } else {
                /* Остаток меньше 32 байт — отдаём весь блок целиком */
                *curr = BT_PACK(oldSize, 1);
                *BT_FOOTER(curr) = BT_PACK(oldSize, 1);

                pCMe->m_iAllocSize += (uint32_t)oldSize;
            }

            pCMe->m_iBlockNum++;
            return (void*)((byte_t*)curr + sizeof(BT_TAG));
        }
        curr = BT_NEXT_HDR(curr);
    }

    return 0; /* Память закончилась */
}

/*
 *
 * <сводка>
 *   Функция Free
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    BT_TAG* curr = 0;
    BT_TAG* prev = 0;
    BT_TAG* next = 0;
    uint64_t size = 0;
    uint64_t prevUsed = 0;
    uint64_t nextUsed = 0;

    if (me == 0 || pv == 0) {
        return;
    }

    curr = (BT_TAG*)((byte_t*)pv - sizeof(BT_TAG));
    if (!BT_IS_USED(curr)) {
        return; /* Защита от повторного Free */
    }

    size = BT_GET_SIZE(curr);
    pCMe->m_iAllocSize -= (uint32_t)size;
    pCMe->m_iBlockNum--;

    prevUsed = BT_IS_USED(BT_PREV_FOOTER(curr));
    next = BT_NEXT_HDR(curr);
    nextUsed = BT_IS_USED(next);

    if (prevUsed && nextUsed) {
        /* 1. Оба соседа заняты */
        *curr = BT_PACK(size, 0);
        *BT_FOOTER(curr) = BT_PACK(size, 0);
    } else if (prevUsed && !nextUsed) {
        /* 2. Сливаемся со следующим */
        size += BT_GET_SIZE(next);
        *curr = BT_PACK(size, 0);
        *BT_FOOTER(curr) = BT_PACK(size, 0);
    } else if (!prevUsed && nextUsed) {
        /* 3. Сливаемся с предыдущим */
        prev = BT_PREV_HDR(curr);
        size += BT_GET_SIZE(prev);
        *prev = BT_PACK(size, 0);
        *BT_FOOTER(prev) = BT_PACK(size, 0);
    } else {
        /* 4. Сливаемся с обоими соседями */
        prev = BT_PREV_HDR(curr);
        size += BT_GET_SIZE(prev) + BT_GET_SIZE(next);
        *prev = BT_PACK(size, 0);
        *BT_FOOTER(prev) = BT_PACK(size, 0);
    }
}

/*
 *
 * <сводка>
 *   Функция Realloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    BT_TAG* curr = 0;
    BT_TAG* next = 0;
    BT_TAG* rem = 0;
    uint64_t curSize = 0;
    uint64_t reqSize = 0;
    uint64_t nextSize = 0;
    uint64_t combined = 0;
    uint64_t remSize = 0;
    uint32_t copyLen = 0;
    void* newPv = 0;

    if (me == 0) {
        return 0;
    }
    if (pv == 0) {
        return me->pVTbl->Alloc(me, size);
    }
    if (size == 0) {
        me->pVTbl->Free(me, pv);
        return 0;
    }

    reqSize = ((uint64_t)size + 2 * sizeof(BT_TAG) + (BT_ALIGN - 1)) & ~(BT_ALIGN - 1);
    if (reqSize < BT_MIN_BLOCK) {
        reqSize = BT_MIN_BLOCK;
    }

    curr = (BT_TAG*)((byte_t*)pv - sizeof(BT_TAG));
    curSize = BT_GET_SIZE(curr);

    if (reqSize <= curSize) {
        remSize = curSize - reqSize;
        if (remSize >= BT_MIN_BLOCK) {
            *curr = BT_PACK(reqSize, 1);
            *BT_FOOTER(curr) = BT_PACK(reqSize, 1);

            rem = BT_NEXT_HDR(curr);
            *rem = BT_PACK(remSize, 0);
            *BT_FOOTER(rem) = BT_PACK(remSize, 0);

            pCMe->m_iAllocSize -= (uint32_t)remSize;

            next = BT_NEXT_HDR(rem);
            if (!BT_IS_USED(next)) {
                combined = remSize + BT_GET_SIZE(next);
                *rem = BT_PACK(combined, 0);
                *BT_FOOTER(rem) = BT_PACK(combined, 0);
            }
        }
        return pv;
    }

    next = BT_NEXT_HDR(curr);
    if (!BT_IS_USED(next)) {
        nextSize = BT_GET_SIZE(next);
        combined = curSize + nextSize;
        if (combined >= reqSize) {
            remSize = combined - reqSize;
            if (remSize >= BT_MIN_BLOCK) {
                *curr = BT_PACK(reqSize, 1);
                *BT_FOOTER(curr) = BT_PACK(reqSize, 1);

                rem = BT_NEXT_HDR(curr);
                *rem = BT_PACK(remSize, 0);
                *BT_FOOTER(rem) = BT_PACK(remSize, 0);

                pCMe->m_iAllocSize += (uint32_t)(reqSize - curSize);
            } else {
                *curr = BT_PACK(combined, 1);
                *BT_FOOTER(curr) = BT_PACK(combined, 1);

                pCMe->m_iAllocSize += (uint32_t)nextSize;
            }
            return pv;
        }
    }

    newPv = me->pVTbl->Alloc(me, size);
    if (newPv == 0) {
        return 0;
    }
    copyLen = (uint32_t)(curSize - 2 * sizeof(BT_TAG));
    if (size < copyLen) {
        copyLen = size;
    }
    me->pVTbl->Copy(me, newPv, pv, copyLen);
    me->pVTbl->Free(me, pv);

    return newPv;
}

void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size) {
    byte_t* dst = (byte_t*)pvDst;
    const byte_t* src = (const byte_t*)pvSrc;
    uint32_t i = 0;

    if (pvDst == 0 || pvSrc == 0 || size == 0) {
        return pvDst;
    }
    if (dst < src || dst >= src + size) {
        for (i = 0; i < size; i++) {
            dst[i] = src[i];
        }
    } else {
        for (i = size; i > 0; i--) {
            dst[i - 1] = src[i - 1];
        }
    }
    return pvDst;
}

void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size) {
    byte_t* dst = (byte_t*)pvDst;
    uint32_t i = 0;

    if (pvDst == 0 || size == 0) {
        return pvDst;
    }
    for (i = 0; i < size; i++) {
        dst[i] = (byte_t)Fill;
    }
    return pvDst;
}

int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size) {
    const byte_t* p1 = (const byte_t*)pv1;
    const byte_t* p2 = (const byte_t*)pv2;
    uint32_t i = 0;

    if (pv1 == pv2 || size == 0) {
        return 0;
    }
    if (pv1 == 0) {
        return -1;
    }
    if (pv2 == 0) {
        return 1;
    }
    for (i = 0; i < size; i++) {
        if (p1[i] != p2[i]) {
            return (p1[i] < p2[i]) ? -1 : 1;
        }
    }
    return 0;
}
