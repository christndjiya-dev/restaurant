#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 1. CLASSE PLAT

class Plat {
private:
    string nom; // le nom du plat
    float prix; // le prix du plat

public:
    // Constructeur par défaut
    Plat() : nom("Inconnu"), prix(0.0) {}

    // Constructeur avec paramètres
    Plat(string n, float p) : nom(n), prix(p) {}

    // Getters et Setters [cite: 17]
    string getNom() const { return nom; }
    void setNom(string n) { nom = n; }

    float getPrix() const { return prix; }
    void setPrix(float p) { prix = p; }

    // Méthode d'affichage
    void afficherPlat() const {
        cout << nom << " : " << prix << " euros" << endl;
    }
};


// 2. CLASSE MENU

class Menu {
private:
    vector<Plat> plats; // tableau dynamique des plats

public:
    // Ajouter un plat au menu
    void ajouterPlat(Plat p) {
        plats.push_back(p);
    }

    // Afficher tous les plats disponibles
    void afficherMenu() const {
        for (const auto& p : plats) {
            p.afficherPlat();
        }
    }

    // Chercher un plat par son nom
    void chercherPlat(string nomCherche) const {
        for (const auto& p : plats) {
            if (p.getNom() == nomCherche) {
                cout << "Plat trouve : ";
                p.afficherPlat();
                return;
            }
        }
        cout << "Le plat '" << nomCherche << "' n'existe pas." << endl;
    }
};


// 3. CLASSE COMMANDE

class Commande {
private:
    int idCommande; // identifiant unique
    vector<Plat> platsCommandes; // plats commandés
    float total; // total de la commande

public:
    // Constructeurs
    Commande() : idCommande(0), total(0.0) {}
    Commande(int id) : idCommande(id), total(0.0) {}

    int getId() const { return idCommande; }

    // Ajouter un plat à la commande
    void ajouterPlat(Plat p) {
        platsCommandes.push_back(p);
    }

    // Calculer le montant total
    void calculerTotal() {
        total = 0;
        for (const auto& p : platsCommandes) {
            total += p.getPrix();
        }
    }

    // Afficher les détails et le total
    void afficherCommande() const {
        cout << "Commande #" << idCommande << " :" << endl;
        for (const auto& p : platsCommandes) {
            p.afficherPlat();
        }
        cout << "TOTAL : " << total << " euros" << endl;
    }
};


// 4. CLASSE RESTAURANT

class Restaurant {
private:
    Menu menu; // le menu du restaurant
    vector<Commande> commandes; // les commandes des clients

public:
    // Getter pour accéder au menu
    Menu& getMenu() { return menu; }

    // Ajouter une commande
    void ajouterCommande(Commande c) {
        commandes.push_back(c);
    }

    // Afficher toutes les commandes
    void afficherCommandes() const {
        for (const auto& c : commandes) {
            c.afficherCommande();
            cout << "-----------------------" << endl;
        }
    }

    // Générer une facture spécifique
    void genererFacture(int id) const {
        for (const auto& c : commandes) {
            if (c.getId() == id) {
                cout << "=== FACTURE CLIENT ===" << endl;
                c.afficherCommande();
                cout << "======================" << endl;
                return;
            }
        }
        cout << "Erreur : Commande #" << id << " introuvable." << endl;
    }
};


// MAIN : EXEMPLE D'UTILISATION

int main() {
    Restaurant restaurant;

    // 1. Création et ajout de plats
    Plat plat1("Pizza Margherita", 8.50);
    Plat plat2("Spaghetti Carbonara", 12.00);
    Plat plat3("Tiramisu", 5.50);

    restaurant.getMenu().ajouterPlat(plat1);
    restaurant.getMenu().ajouterPlat(plat2);
    restaurant.getMenu().ajouterPlat(plat3);

    // 2. Affichage du menu
    cout << "--- MENU DU RESTAURANT ---" << endl;
    restaurant.getMenu().afficherMenu();
    cout << endl;

    // 3. Création d'une commande
    Commande commande1(1);
    commande1.ajouterPlat(plat1);
    commande1.ajouterPlat(plat3);
    commande1.calculerTotal(); //

    // 4. Enregistrement au restaurant
    restaurant.ajouterCommande(commande1);

    // 5. Affichage final et facture
    cout << "LISTE DES COMMANDES :" << endl;
    restaurant.afficherCommandes();

    cout << "\nGENERATION DE LA FACTURE 1 :" << endl;
    restaurant.genererFacture(1);

    return 0;
}
