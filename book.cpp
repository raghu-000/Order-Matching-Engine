#include <iterator>
#include <iostream>
#include <list>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

struct Order { int id, qty; };
using Levels = map<int, list<Order>>;
struct Book {
    Levels bids, asks;
    set<int> used;

    void submit(bool buy, int id, int price, int qty) {
        // A zero price requests a market order.
        if (id <= 0 || price < 0 || qty <= 0 ||
            !used.insert(id).second) {
            cout << "REJECT\n";
            return;
        }
        auto& other = buy ? asks : bids;
        while (qty && !other.empty()) {
            auto best = buy ? other.begin() : prev(other.end());
            int p = best->first;
            if (price && (buy ? p > price : p < price)) break;
            auto& line = best->second;
            auto& first = line.front();
            int n = min(qty, first.qty);
            cout << "FILL " << id << ' ' << first.id
                 << ' ' << p << ' ' << n << '\n';
            qty -= n;
            first.qty -= n;
            if (!first.qty) line.pop_front();
            if (line.empty()) other.erase(best);
        }
        if (qty && price)
            (buy ? bids : asks)[price].push_back({id, qty});
        if (qty && !price) cout << "EXPIRED " << qty << '\n';
    }

    bool cancel(int id) {
        for (auto side : {&bids, &asks}) {
            for (auto& [price, line] : *side) {
                for (auto it = line.begin(); it != line.end(); ++it) {
                    if (it->id != id) continue;
                    line.erase(it);
                    if (line.empty()) side->erase(price);
                    return true;
                }
            }
        }
        return false;
    }
};

int main() {
    Book book;
    char op;
    int id, price, qty;
    while (cin >> op >> id) {
        if (op == 'C') {
            cout << (book.cancel(id) ? "CANCELLED\n" : "MISSING\n");
        } else {
            if ((op != 'B' && op != 'S') || !(cin >> price >> qty))
                return 1;
            book.submit(op == 'B', id, price, qty);
        }
    }
}
