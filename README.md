# Musiqa pleyer pleylisti (DSA Loyiha 3)

Doiraviy ikki tomonlama bog'langan ro'yxat (**Circular Doubly Linked List**) asosida yaratilgan konsol musiqa pleylisti loyihasi.

## Buyruqlar
- `+ <nom>` — pleylist oxiriga trek qo'shadi
- `>` — keyingi trekka o'tadi (oxirgisidan keyin birinchisiga)
- `<` — oldingi trekka o'tadi (birinchisidan oldin oxirgisiga)
- `- <nom>` — trekni o'chiradi (joriy trek o'chirilsa, keyingisiga o'tadi)
- `s` / `sh` — Fisher–Yates algoritmi (`mt19937`, urug' `42`) bilan aralashtiradi
- `p` / `l` — pleylistni ko'rsatadi (`>` belgisi bilan joriy trek ko'rsatiladi)
- `h` — buyruqlar yordami
- `q` — chiqish

## Nima uchun doiraviy ro'yxat?
Pleylistda oxirgi trekdan birinchisiga va birinchisidan oxirgisiga uzluksiz o'tish uchun `next` va `prev` ko'rsatkichlari yopiq halqa hosil qiladi.

## Ishga tushirish
1. Loyihani **CLion**'da oching.
2. **Run** (`Shift + F10`) tugmasini bosing.

## Namuna chiqish
> + A
> + B
> + C
> p
 >  1. A   <-- joriy
    2. B
    3. C
> >
[>] Keyingi trek: B
> <
[<] Oldingi trek: A
> - C
[-] "C" o'chirildi. Joriy trek: A