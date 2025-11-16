// EXERCIICE1.CPP
#include <iostream>
#include <set>
#include <vector>
#include <list>
#include <string>
#include <algorithm> // std::find
#include <iterator>  // std::begin, std::end

// 1) Créer un set<int> rempli de 1 à 100
std::set<int> make_set_1_to_100() {
    std::set<int> s;
    for (int i = 1; i <= 100; ++i) s.insert(i);
    return s;
}

// 2) Fonction de recherche qui prend un set et une valeur
bool found_in_set(const std::set<int>& s, int value) {
    return s.find(value) != s.end();
}

// 3) Modifier pour prendre deux itérateurs de set<int>
bool found_in_range(std::set<int>::const_iterator begin,
                    std::set<int>::const_iterator end,
                    int value) {
    return std::find(begin, end, value) != end;
}

// 4) Rendre la fonction template pour accepter n'importe quel itérateur
template<typename Iterator, typename T>
bool contains(Iterator begin, Iterator end, const T& value) {
    return std::find(begin, end, value) != end;
}

int main() {
    // Utilisation pour le set 1..100
    auto s = make_set_1_to_100();
    std::cout << "50 dans set (found_in_set) ? " << (found_in_set(s, 50) ? "oui" : "non") << '\n';
    std::cout << "150 dans set (found_in_set) ? " << (found_in_set(s, 150) ? "oui" : "non") << '\n';

    // Utilisation de la version avec itérateurs de set<int>
    std::cout << "25 dans set (found_in_range) ? "
              << (found_in_range(s.cbegin(), s.cend(), 25) ? "oui" : "non") << '\n';

    // Exemples d'appel de la template sur différents conteneurs/types:

    // vecteur de string
    std::vector<std::string> vs = { "hello", "world", "C++" };
    std::cout << "\"world\" dans vector<string> ? "
              << (contains(vs.begin(), vs.end(), std::string("world")) ? "oui" : "non") << '\n';

    // liste d'entiers
    std::list<int> li = { 2, 4, 6, 8 };
    std::cout << "6 dans list<int> ? "
              << (contains(li.begin(), li.end(), 6) ? "oui" : "non") << '\n';

    // tableau classique de float
    float arr[] = { 1.1f, 2.2f, 3.3f };
    std::cout << "2.2 dans tableau float ? "
              << (contains(std::begin(arr), std::end(arr), 2.2f) ? "oui" : "non") << '\n';

    return 0;
}