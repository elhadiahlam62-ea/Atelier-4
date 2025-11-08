#include <iostream>
#include <vector>
#include <string>
#include <memory> 
// Classe de base Ressource
class Ressource {
protected:
    int id;
    std::string titre;
    std::string auteur;
    int annee;
public:
    Ressource(int id, const std::string& titre, const std::string& auteur, int annee)
        : id(id), titre(titre), auteur(auteur), annee(annee) {}

    // Getters publics pour accès contrôlé
    std::string getTitre() const { return titre; }
    std::string getAuteur() const { return auteur; }
    int getAnnee() const { return annee; }
    virtual void afficherInfos() const {
        std::cout << "ID: " << id << ", Titre: " << titre << ", Auteur: " << auteur << ", Annee: " << annee << std::endl;
    }
    virtual void telecharger() const {
        std::cout << "Telechargement de la ressource de base." << std::endl;
    }
    // Surcharge de l'opérateur ==
    bool operator==(const Ressource& autre) const {
        return id == autre.id;
    }
};
// Classe Telechargeable
class Telechargeable {
public:
    virtual void telecharger() const {
        std::cout << "Telechargement via Telechargeable." << std::endl;
    }

    void afficherMessage() const {
        std::cout << "Message de Telechargeable." << std::endl;
    }
};
// Classe dérivée Livre
class Livre : public Ressource, public Telechargeable {
private:
    int nombrePages;

public:
    Livre(int id, const std::string& titre, const std::string& auteur, int annee, int nombrePages)
        : Ressource(id, titre, auteur, annee), nombrePages(nombrePages) {}

    void afficherInfos() const override {
        Ressource::afficherInfos();
        std::cout << "Nombre de pages: " << nombrePages << std::endl;
    }

    void telecharger() const override {
        Telechargeable::telecharger();
    }
};
// Classe dérivée Magazine
class Magazine : public Ressource, public Telechargeable {
private:
    int numero;

public:
    Magazine(int id, const std::string& titre, const std::string& auteur, int annee, int numero)
        : Ressource(id, titre, auteur, annee), numero(numero) {}

    void afficherInfos() const override {
        Ressource::afficherInfos();
        std::cout << "Numero: " << numero << std::endl;
    }

    void telecharger() const override {
        Telechargeable::telecharger();
    }
};
// Classe dérivée Video
class Video : public Ressource, public Telechargeable {
private:
    int duree; // en minutes

public:
    Video(int id, const std::string& titre, const std::string& auteur, int annee, int duree)
        : Ressource(id, titre, auteur, annee), duree(duree) {}

    void afficherInfos() const override {
        Ressource::afficherInfos();
        std::cout << "Duree: " << duree << " minutes" << std::endl;
    }

    void telecharger() const override {
        Telechargeable::telecharger();
    }
};
// Classe Mediatheque
class Mediatheque {
private:
    std::vector<std::shared_ptr<Ressource>> ressources;

public:
    void ajouter(std::shared_ptr<Ressource> r) {
        ressources.push_back(r);
    }

    void afficher() const {
        for (const auto& r : ressources) {
            r->afficherInfos();
            std::cout << std::endl;
        }
    }
    // Surcharge de rechercher
    std::vector<std::shared_ptr<Ressource>> rechercher(const std::string& titre) const {
        std::vector<std::shared_ptr<Ressource>> resultats;
        for (const auto& r : ressources) {
            if (r->getTitre() == titre) {  // Utilisation du getter
                resultats.push_back(r);
            }
        }
        return resultats;
    }
    std::vector<std::shared_ptr<Ressource>> rechercher(int annee) const {
        std::vector<std::shared_ptr<Ressource>> resultats;
        for (const auto& r : ressources) {
            if (r->getAnnee() == annee) {  // Utilisation du getter
                resultats.push_back(r);
            }
        }
        return resultats;
    }
    std::vector<std::shared_ptr<Ressource>> rechercher(const std::string& auteur, int annee) const {
        std::vector<std::shared_ptr<Ressource>> resultats;
        for (const auto& r : ressources) {
            if (r->getAuteur() == auteur && r->getAnnee() == annee) {  // Utilisation des getters
                resultats.push_back(r);
            }
        }
        return resultats;
    }
};
// Fonction main
int main() {
    Mediatheque mediatheque;
    // Créer des objets
    auto livre1 = std::make_shared<Livre>(1, "Le Petit Prince", "Antoine de Saint-Exupéry", 1943, 96);
    auto magazine1 = std::make_shared<Magazine>(2, "Science et Vie", "Collectif", 2023, 150);
    auto video1 = std::make_shared<Video>(3, "Inception", "Christopher Nolan", 2010, 148);
    auto livre2 = std::make_shared<Livre>(4, "1984", "George Orwell", 1949, 328);
    // Ajouter à la médiathèque
    mediatheque.ajouter(livre1);
    mediatheque.ajouter(magazine1);
    mediatheque.ajouter(video1);
    mediatheque.ajouter(livre2);
    // Afficher toutes les ressources
    std::cout << "Toutes les ressources :" << std::endl;
    mediatheque.afficher();
    // Tester afficherInfos et telecharger avec qualification
    std::cout << "Test afficherInfos et telecharger pour Livre :" << std::endl;
    livre1->afficherInfos();
    livre1->Telechargeable::telecharger(); 
    livre1->Ressource::telecharger(); 
    // Comparer deux ressources
    std::cout << "Comparaison de livre1 et livre2 (même ID ?): " << (*livre1 == *livre2) << std::endl;
    auto livre3 = std::make_shared<Livre>(1, "Autre Livre", "Autre Auteur", 2000, 100); // Même ID que livre1
    std::cout << "Comparaison de livre1 et livre3 (même ID ?): " << (*livre1 == *livre3) << std::endl;
    // Tester rechercher
    std::cout << "Recherche par titre '1984' :" << std::endl;
    auto resultatsTitre = mediatheque.rechercher("1984");
    for (const auto& r : resultatsTitre) {
        r->afficherInfos();
    }
    std::cout << "Recherche par annee 1943 :" << std::endl;
    auto resultatsAnnee = mediatheque.rechercher(1943);
    for (const auto& r : resultatsAnnee) {
        r->afficherInfos();
    }
    std::cout << "Recherche par auteur 'Antoine de Saint-Exupéry' et annee 1943 :" << std::endl;
    auto resultatsAuteurAnnee = mediatheque.rechercher("Antoine de Saint-Exupéry", 1943);
    for (const auto& r : resultatsAuteurAnnee) {
        r->afficherInfos();
    }

    return 0;
}
