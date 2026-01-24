# Konkurs Adepci IT – Rozwiązanie Zadania
**Kandydat:** Julia Młynarczyk

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![FastText](https://img.shields.io/badge/FastText-AI-blue?style=for-the-badge)
![Git LFS](https://img.shields.io/badge/Git-LFS-orange?style=for-the-badge)

## Opis zadania
Projekt polega na automatycznym odszyfrowaniu wiadomości zakodowanej **Szyfrem Cezara** oraz wyodrębnieniu ukrytych w niej adresów e-mail. 

Głównym wyzwaniem było zautomatyzowanie wyboru poprawnego przesunięcia alfabetu z 26 możliwych wariantów. Zastosowałam rozwiązanie oparte na **Sztucznej Inteligencji**, która samodzielnie ocenia "logiczność" i prawdopodobieństwo wystąpienia języka polskiego w każdym z wygenerowanych tekstów.

## Rozwiązanie techniczne
Program realizuje proces w następujących krokach:
1. **Brute-force:** Generuje wszystkie 26 możliwych przesunięć Szyfru Cezara.
2. **Analiza AI (FastText):** Każdy wariant jest sprawdzany przez model językowy `lid.176.bin`. Wykorzystywane są n-gramy znakowe, co pozwala modelowi rozpoznać język polski nawet w tekstach, w których brakuje polskich znaków diakrytycznych (ą, ę, ś, ć...).
3. **Selekcja:** Algorytm wybiera ten wariant, dla którego model zwrócił najwyższą pewność dla etykiety `__label__pl`.
4. **Ekstrakcja danych:** Po odszyfrowaniu, program używa wyrażeń regularnych (**Regex**), aby precyzyjnie wyodrębnić adresy e-mail z tekstu.

## Instalacja i wymagania
Projekt został przygotowany w środowisku **Visual Studio 2022** przy użyciu standardu **C++17**.

### Model językowy (Git LFS)
Model FastText `lid.176.bin` (ok. 126 MB) jest częścią repozytorium i jest zarządzany przez **Git LFS**. 

**Aby poprawnie pobrać model po sklonowaniu repozytorium, upewnij się, że masz zainstalowany Git
