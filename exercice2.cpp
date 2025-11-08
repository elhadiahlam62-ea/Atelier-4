#include <iostream>
#include <vector>
#include <string>
#include <memory> 

// Classe Client
class Client {
private:
    std::string nom;
    std::string cin;
    int idClient;

public:
    Client(const std::string& nom, const std::string& cin, int idClient)
        : nom(nom), cin(cin), idClient(idClient) {}

    // Accès limité (pas d'accesseurs publics pour données sensibles, mais Banque peut y accéder)
    friend class Banque; // Banque peut accéder aux détails pour audit
    friend class AgentBancaire; // Agent peut consulter pour opérations
};

// Classe CompteBancaire
class CompteBancaire {
private:
    int numeroCompte;
    double solde;
    std::string codeSecret; // Donnée sensible, non accessible publiquement
    std::shared_ptr<Client> proprietaire;

public:
    CompteBancaire(int numeroCompte, double soldeInitial, const std::string& codeSecret, std::shared_ptr<Client> proprietaire)
        : numeroCompte(numeroCompte), solde(soldeInitial), codeSecret(codeSecret), proprietaire(proprietaire) {}

    // Méthodes publiques pour opérations normales
    void deposer(double montant) {
        if (montant > 0) {
            solde += montant;
            std::cout << "Depot de " << montant << " sur le compte " << numeroCompte << ". Nouveau solde : " << solde << std::endl;
        }
    }

    bool retirer(double montant) {
        if (montant > 0 && solde >= montant) {
            solde -= montant;
            std::cout << "Retrait de " << montant << " du compte " << numeroCompte << ". Nouveau solde : " << solde << std::endl;
            return true;
        } else {
            std::cout << "Retrait impossible : solde insuffisant ou montant invalide." << std::endl;
            return false;
        }
    }

    // Accès limité via amis
    friend class AgentBancaire; // Pour consulter code secret et transferts
    friend class Banque; // Pour audit
};

// Classe AgentBancaire
class AgentBancaire {
public:
    // Consulter le code secret (accès privé)
    void consulterCodeSecret(const CompteBancaire& compte) const {
        std::cout << "Code secret du compte " << compte.numeroCompte << " : " << compte.codeSecret << std::endl;
    }

    // Effectuer un transfert entre comptes
    void transferer(CompteBancaire& source, CompteBancaire& destination, double montant) {
        if (source.retirer(montant)) {
            destination.deposer(montant);
            std::cout << "Transfert de " << montant << " de compte " << source.numeroCompte << " vers " << destination.numeroCompte << " effectue." << std::endl;
        }
    }
};

// Classe Banque
class Banque {
private:
    std::vector<std::shared_ptr<Client>> clients;
    std::vector<std::shared_ptr<CompteBancaire>> comptes;

public:
    void ajouterClient(std::shared_ptr<Client> client) {
        clients.push_back(client);
    }

    void ajouterCompte(std::shared_ptr<CompteBancaire> compte) {
        comptes.push_back(compte);
    }

    // Afficher les détails (pour audit interne, accès aux privés)
    void afficherRapportAudit() const {
        std::cout << "Rapport d'audit de la banque :" << std::endl;
        for (const auto& compte : comptes) {
            std::cout << "Compte " << compte->numeroCompte << " - Proprietaire : " << compte->proprietaire->nom
                      << " (CIN: " << compte->proprietaire->cin << ", ID: " << compte->proprietaire->idClient
                      << ") - Solde : " << compte->solde << " - Code secret : " << compte->codeSecret << std::endl;
        }
    }

    // Transfert via agent (pour simulation)
    void effectuerTransfertViaAgent(AgentBancaire& agent, int numSource, int numDest, double montant) {
        auto source = trouverCompte(numSource);
        auto dest = trouverCompte(numDest);
        if (source && dest) {
            agent.transferer(*source, *dest, montant);
        } else {
            std::cout << "Comptes non trouves." << std::endl;
        }
    }

private:
    std::shared_ptr<CompteBancaire> trouverCompte(int numero) {
        for (auto& compte : comptes) {
            if (compte->numeroCompte == numero) return compte;
        }
        return nullptr;
    }
};

// Fonction main
int main() {
    Banque banque;
    AgentBancaire agent;

    // Créer des clients
    auto client1 = std::make_shared<Client>("Alice Dupont", "CIN123", 1);
    auto client2 = std::make_shared<Client>("Bob Martin", "CIN456", 2);

    // Créer des comptes
    auto compte1 = std::make_shared<CompteBancaire>(1001, 1000.0, "SECRET123", client1);
    auto compte2 = std::make_shared<CompteBancaire>(1002, 500.0, "SECRET456", client2);

    // Ajouter à la banque
    banque.ajouterClient(client1);
    banque.ajouterClient(client2);
    banque.ajouterCompte(compte1);
    banque.ajouterCompte(compte2);

    // Simuler des opérations
    std::cout << "Operations initiales :" << std::endl;
    compte1->deposer(200.0);
    compte2->retirer(100.0);

    // Transfert via agent
    std::cout << "\nTransfert via agent :" << std::endl;
    banque.effectuerTransfertViaAgent(agent, 1001, 1002, 300.0);

    // Consulter code secret via agent
    std::cout << "\nConsultation du code secret via agent :" << std::endl;
    agent.consulterCodeSecret(*compte1);

    // Afficher rapport d'audit
    std::cout << "\nRapport d'audit :" << std::endl;
    banque.afficherRapportAudit();

    return 0;
}
