#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Node {
    string trek;
    Node* next;
    Node* prev;

    explicit Node(const string& nom) : trek(nom), next(nullptr), prev(nullptr) {}
};

class Playlist {
private:
    Node* head;
    Node* joriy;
    int soni;

    static string trim(const string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    Node* tugunniTop(const string& nom) const {
        if (!head) return nullptr;
        Node* cur = head;
        do {
            if (cur->trek == nom) return cur;
            cur = cur->next;
        } while (cur != head);
        return nullptr;
    }

public:
    Playlist() : head(nullptr), joriy(nullptr), soni(0) {}

    ~Playlist() {
        tozalash();
    }

    Playlist(const Playlist&) = delete;
    Playlist& operator=(const Playlist&) = delete;

    void tozalash() {
        if (!head) return;
        Node* cur = head->next;
        while (cur != head) {
            Node* keyingiTugun = cur->next;
            delete cur;
            cur = keyingiTugun;
        }
        delete head;
        head = nullptr;
        joriy = nullptr;
        soni = 0;
    }

    // + <nom>
    void qosh(const string& rawNom) {
        string nom = trim(rawNom);
        if (nom.empty()) {
            cout << "[!] Trek nomi bo'sh bo'lishi mumkin emas.\n";
            return;
        }

        Node* yangi = new Node(nom);
        if (!head) {
            head = yangi;
            yangi->next = yangi;
            yangi->prev = yangi;
            joriy = yangi;
        } else {
            Node* tail = head->prev;
            tail->next = yangi;
            yangi->prev = tail;
            yangi->next = head;
            head->prev = yangi;
        }
        ++soni;
        cout << "[+] Qo'shildi: \"" << nom << "\" (Jami: " << soni << ")\n";
    }

    // >
    void keyingi() {
        if (!joriy) {
            cout << "[!] Pleylist bo'sh.\n";
            return;
        }
        joriy = joriy->next;
        cout << "[>] Keyingi: " << joriy->trek << "\n";
    }

    // <
    void oldingi() {
        if (!joriy) {
            cout << "[!] Pleylist bo'sh.\n";
            return;
        }
        joriy = joriy->prev;
        cout << "[<] Oldingi: " << joriy->trek << "\n";
    }

    // - <nom>
    void ochir(const string& rawNom) {
        string nom = trim(rawNom);
        if (!head) {
            cout << "[!] Pleylist bo'sh.\n";
            return;
        }

        Node* target = tugunniTop(nom);
        if (!target) {
            cout << "[!] \"" << nom << "\" topilmadi.\n";
            return;
        }

        if (soni == 1 && target == head) {
            delete target;
            head = nullptr;
            joriy = nullptr;
            soni = 0;
            cout << "[-] \"" << nom << "\" o'chirildi. Pleylist bo'sh.\n";
            return;
        }

        bool joriyOchirildi = (target == joriy);
        Node* keyingiJoriy = target->next;

        if (target == head) {
            head = target->next;
        }

        target->prev->next = target->next;
        target->next->prev = target->prev;

        delete target;
        --soni;

        if (joriyOchirildi) {
            joriy = keyingiJoriy;
        }

        cout << "[-] \"" << nom << "\" o'chirildi. Joriy: "
             << (joriy ? joriy->trek : "Yo'q") << "\n";
    }

    // s / sh
    void aralashtir(unsigned int seed = 42) {
        if (soni < 2) {
            cout << "[!] Aralashtirish uchun kamida 2 ta trek kerak.\n";
            return;
        }

        string joriyNom = joriy ? joriy->trek : "";

        vector<string> treklar;
        treklar.reserve(soni);

        Node* cur = head;
        for (int i = 0; i < soni; ++i) {
            treklar.push_back(cur->trek);
            cur = cur->next;
        }

        mt19937 rng(seed);
        for (int i = static_cast<int>(treklar.size()) - 1; i > 0; --i) {
            int j = static_cast<int>(rng() % static_cast<unsigned int>(i + 1));
            swap(treklar[i], treklar[j]);
        }

        // Tugunlardagi trek nomlarini yangilash
        cur = head;
        for (int i = 0; i < soni; ++i) {
            cur->trek = treklar[i];
            cur = cur->next;
        }

        // Aralashtirilgan ro'yxatning boshidagi trek joriy bo'lsin
        joriy = head;

        cout << "[~] Aralashtirildi (seed=" << seed << "). Joriy: "
             << joriy->trek << "\n";

        cout << "[~] Aralashtirildi (seed=" << seed << "). Joriy: "
             << (joriy ? joriy->trek : "Yo'q") << "\n";
    }

    // p / l
    void korsat() const {
        cout << "\n========================================\n";
        cout << "           PLELIST (" << soni << " ta trek)\n";
        cout << "========================================\n";

        if (!head) {
            cout << "  (Pleylist bo'sh)\n";
            cout << "========================================\n\n";
            return;
        }

        Node* cur = head;
        int idx = 1;
        do {
            string belgi = (cur == joriy) ? ">" : " ";
            cout << " " << belgi << " " << setw(2) << idx << ". " << cur->trek;
            if (cur == joriy) {
                cout << "   <-- joriy";
            }
            cout << "\n";
            cur = cur->next;
            ++idx;
        } while (cur != head);

        cout << "========================================\n\n";
    }
};

static void menyuniChiqar() {
    cout << "\n--- Tezkor buyruqlar ---\n"
         << "  + <nom>  - Trek qo'shish (masalan: + A)\n"
         << "  - <nom>  - Trekni o'chirish (masalan: - C)\n"
         << "  >        - Keyingi trek\n"
         << "  <        - Oldingi trek\n"
         << "  s / sh   - Aralashtirish (Fisher-Yates, seed=42)\n"
         << "  p / l    - Pleylistni ko'rsatish\n"
         << "  h        - Buyruqlar yordami\n"
         << "  q        - Chiqish\n"
         << "------------------------\n";
}

int main() {
    Playlist pleyer;

    cout << "=== Musiqa Pleyer Pleylisti ===\n";
    menyuniChiqar();

    string satr;
    while (true) {
        cout << "> ";
        if (!getline(cin, satr)) {
            break;
        }

        size_t first = satr.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }
        satr = satr.substr(first);

        size_t spacePos = satr.find_first_of(" \t");
        string buyruq = (spacePos == string::npos) ? satr : satr.substr(0, spacePos);
        string arg = (spacePos == string::npos) ? "" : satr.substr(spacePos + 1);

        if (buyruq == "+") {
            pleyer.qosh(arg);
        } else if (buyruq == "-") {
            pleyer.ochir(arg);
        } else if (buyruq == ">") {
            pleyer.keyingi();
        } else if (buyruq == "<") {
            pleyer.oldingi();
        } else if (buyruq == "s" || buyruq == "sh") {
            pleyer.aralashtir(42);
        } else if (buyruq == "p" || buyruq == "l") {
            pleyer.korsat();
        } else if (buyruq == "h") {
            menyuniChiqar();
        } else if (buyruq == "q") {
            cout << "Dastur yakunlandi.\n";
            break;
        } else {
            cout << "[!] Noma'lum buyruq: \"" << buyruq << "\". Yordam uchun 'h' bosing.\n";
        }
    }

    return 0;
}