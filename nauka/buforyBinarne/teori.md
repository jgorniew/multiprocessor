# Protokoły LIP i ALP – projekt PSIR

## 1. Wprowadzenie

W projekcie **PSIR – Emulacja rozproszonego multiprocesora** komunikacja pomiędzy węzłami odbywa się z wykorzystaniem dwóch protokołów:

- **LIP** – odpowiada za komunikację pomiędzy bezpośrednio połączonymi węzłami.
- **ALP** – odpowiada za adresowanie logiczne i dostarczanie pakietów do węzła docelowego.

Oba protokoły są implementowane w języku **C** i korzystają z binarnej reprezentacji danych.

---

## 2. LIP – komunikacja na poziomie łącza

### 2.1. Czym jest LIP?

**LIP (Link Interface Protocol)** to protokół odpowiedzialny za przesyłanie danych przez pojedyncze emulowane łącze sieciowe.

Jego podstawowym zadaniem jest zapewnienie komunikacji między bezpośrednimi sąsiadami.

### 2.2. Zadania LIP

- Przesyłanie ramek pomiędzy węzłami.
- Identyfikacja portów komunikacyjnych.
- Przenoszenie pakietów ALP.
- Obsługa potwierdzeń ACK.
- Obsługa retransmisji w przypadku utraty danych.

### 2.3. Przykład działania

Załóżmy, że mamy dwa sąsiadujące węzły:

```text
CPU Node A <---- LIP ----> CPU Node B
```

Przebieg komunikacji:

1. CPU Node A przygotowuje dane.
2. LIP umieszcza dane w ramce.
3. Ramka jest przesyłana przez emulowane łącze.
4. CPU Node B odbiera ramkę.
5. Dane są przekazywane do odpowiedniego modułu.

**Najważniejsze:** LIP zajmuje się komunikacją na pojedynczym łączu, a nie wyznaczaniem całej trasy.

---

## 3. ALP – adresowanie i routing

### 3.1. Czym jest ALP?

**ALP (Addressing Layer Protocol)** odpowiada za komunikację między węzłami, które nie muszą być bezpośrednio połączone.

Jego działanie można porównać do protokołu IP w rzeczywistych sieciach komputerowych.

### 3.2. Zadania ALP

- Adresowanie logiczne węzłów.
- Określanie źródła i odbiorcy pakietu.
- Wyznaczanie lub wykorzystywanie tras komunikacyjnych.
- Przekazywanie pakietów przez węzły pośredniczące.
- Dostarczanie danych do właściwego odbiorcy.

### 3.3. Przykład działania

Załóżmy, że istnieją trzy węzły:

```text
CPU Node A <----> CPU Node B <----> CPU Node C
```

Węzeł A chce wysłać wiadomość do C.

1. ALP tworzy pakiet zawierający adres docelowy C.
2. Pakiet zostaje przekazany do LIP.
3. LIP przesyła go do węzła B.
4. Węzeł B odczytuje adres docelowy ALP.
5. Węzeł B przekazuje pakiet w kierunku C.
6. Węzeł C odbiera pakiet i przetwarza jego zawartość.

**Najważniejsze:** ALP odpowiada za komunikację od źródła do celu, nawet jeżeli wymaga ona przejścia przez kilka węzłów.

---

## 4. Współpraca protokołów LIP i ALP

Oba protokoły realizują różne zadania, ale współpracują ze sobą podczas przesyłania danych.

```text
           CPU Node A
        +---------------+
        |  Aplikacja    |
        +---------------+
        |     ALP       |  <- Adresowanie i routing
        +---------------+
        |     LIP       |  <- Komunikacja z sąsiadem
        +---------------+
        |     UDP       |  <- Rzeczywisty transport
        +---------------+
                |
                v
        Emulator sieci INE
                |
                v
           CPU Node B
        +---------------+
        |     UDP       |
        +---------------+
        |     LIP       |
        +---------------+
        |     ALP       |
        +---------------+
```

### Enkapsulacja

Podczas wysyłania danych:

1. Aplikacja przygotowuje wiadomość.
2. ALP dodaje informacje dotyczące adresowania.
3. LIP umieszcza pakiet ALP we własnej ramce.
4. Ramka jest przesyłana przez UDP w środowisku emulatora.

Schemat logiczny:

```text
+----------------------------------------+
|              Ramka LIP                 |
|  +----------------------------------+  |
|  |           Pakiet ALP             |  |
|  |  +----------------------------+  |  |
|  |  |      Dane aplikacji       |  |  |
|  |  +----------------------------+  |  |
|  +----------------------------------+  |
+----------------------------------------+
```

Po odebraniu danych następuje proces odwrotny, czyli **dekapsulacja**.

---

## 5. Rola INE

**INE (Internet Network Emulator)** emuluje infrastrukturę sieciową, przez którą komunikują się węzły CPU Node.

INE może odwzorowywać połączenia pomiędzy węzłami oraz właściwości emulowanych łączy.

Ważne rozróżnienie:

- **INE** – emuluje środowisko komunikacyjne.
- **LIP** – obsługuje komunikację przez emulowane łącze.
- **ALP** – odpowiada za logiczne adresowanie i przekazywanie pakietów.

INE nie zastępuje funkcji routingu realizowanych przez CPU Node.

---

## 6. Porównanie do modelu TCP/IP

| Element projektu | Odpowiednik w sieciach | Funkcja |
|---|---|---|
| LIP | Ethernet / warstwa łącza danych | Komunikacja z sąsiadem |
| ALP | IP / warstwa sieciowa | Adresowanie i routing |
| UDP | UDP / warstwa transportowa | Transport danych emulatora |
| INE | Infrastruktura sieciowa | Emulacja połączeń |
| CPU Node | Host / router | Przetwarzanie i przekazywanie danych |

Porównanie ma charakter koncepcyjny – protokoły projektu nie muszą implementować wszystkich funkcji swoich rzeczywistych odpowiedników.

---

## 7. Implementacja w języku C

W trakcie implementacji LIP i ALP szczególnie przydatne będą:

### Typy danych

```c
#include <stdint.h>

uint8_t  a;  // 8 bitów
uint16_t b;  // 16 bitów
uint32_t c;  // 32 bity
```

Typy o określonej szerokości pozwalają kontrolować rozmiar poszczególnych pól protokołu.

### Najważniejsze zagadnienia

- **Struktury (`struct`)** – logiczna reprezentacja nagłówków.
- **Tablice bajtów (`uint8_t[]`)** – przechowywanie binarnych ramek.
- **Operacje bitowe** – odczytywanie i ustawianie pól nagłówka.
- **Serializacja** – zamiana pól pakietu na ciąg bajtów.
- **Deserializacja** – odczytywanie pól z otrzymanych bajtów.
- **Kolejność bajtów (endianness)** – prawidłowy zapis liczb wielobajtowych.
- **Sockety UDP** – wysyłanie i odbieranie datagramów.
- **Timeouty** – wykrywanie braku odpowiedzi.
- **Retransmisje** – ponawianie transmisji zgodnie ze specyfikacją.

**Uwaga:** Nie należy zakładać, że surowy zapis struktury C jest zgodny z formatem protokołu. Kompilator może dodawać bajty wyrównujące (`padding`). Bezpiecznym rozwiązaniem jest jawna serializacja pól.

---

## 8. Najważniejsze różnice – podsumowanie

| Cecha | LIP | ALP |
|---|---|---|
| Główne zadanie | Komunikacja na łączu | Komunikacja między węzłami |
| Zakres działania | Bezpośredni sąsiedzi | Cała sieć logiczna |
| Jednostka danych | Ramka | Pakiet |
| Adresowanie | Port / łącze | Adres logiczny |
| Routing | Nie | Tak |
| Przenosi | Pakiety ALP | Dane wyższej warstwy |

### Do zapamiętania

> **LIP:** Jak przesłać dane do bezpośredniego sąsiada?
>
> **ALP:** Jak dostarczyć dane do właściwego węzła docelowego?
>
> **INE:** Przez jakie emulowane łącza odbywa się komunikacja?

---

## 9. Uwaga dotycząca specyfikacji projektu

Niniejsza notatka opisuje koncepcyjną rolę protokołów LIP i ALP.

Dokładne formaty nagłówków, długości pól, mechanizmy potwierdzeń, retransmisji oraz zasady routingu należy ustalić na podstawie oficjalnej specyfikacji projektu PSIR.

Nie należy traktować analogii do Ethernetu i IP jako pełnej definicji protokołów projektowych.