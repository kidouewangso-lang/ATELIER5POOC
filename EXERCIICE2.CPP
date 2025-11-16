#include <iostream>
#include <stdexcept>
#include <limits>

using namespace std;

class Test{
public:
    static const int SIZE = 10;
    static int tableau[];
public :
    static int division(int indice, int diviseur){
        int n = SIZE;
        if (indice < 0 || indice >= n) throw out_of_range("Indice hors limites");
        if (diviseur == 0) throw runtime_error("Division par zero");
        return tableau[indice] / diviseur;
    }
};

int Test::tableau[] = {17, 12, 15, 38, 29, 157, 89, -22, 0, 5} ;

int main() {
    int x, y;

    while (true) {
        cout << "Entrez l’indice de l’entier à diviser: " << endl;
        if (!(cin >> x)) {
            cout << "Entrée invalide pour l'indice. Réessayez." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cout << "Entrez le diviseur: " << endl;
        if (!(cin >> y)) {
            cout << "Entrée invalide pour le diviseur. Réessayez." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try {
            cout << "Le résultat de la division est: " << endl;
            cout << Test::division(x, y) << endl;
            break; // calcul réussi -> sortie de la boucle
        } catch (const exception &e) {
            cerr << "Erreur: " << e.what() << ". Arrêt du programme." << endl;
            return 1;
        }
    }

    return 0;
}