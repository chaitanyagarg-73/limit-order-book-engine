#include <iostream>
#include <map>
#include <list>
#include <string>
#include <iomanip>

using namespace std;

// Define whether an order is a Buy or Sell
enum class Side { BUY, SELL };

// The core Order structure
struct Order {
    int id;
    double price;
    int quantity;
    Side side;
    
    Order(int id, double p, int q, Side s) : id(id), price(p), quantity(q), side(s) {}
};

class OrderBook {
private:
    // Bids (Buyers): Sorted descending (std::greater) so the highest price is first
    map<double, list<Order>, greater<double>> bids;
    
    // Asks (Sellers): Sorted ascending (std::less) so the lowest price is first
    map<double, list<Order>, less<double>> asks;

    void matchOrder() {
        // While there are bids and asks, and the highest bid is >= lowest ask
        while (!bids.empty() && !asks.empty()) {
            auto bestBidLevel = bids.begin();
            auto bestAskLevel = asks.begin();

            if (bestBidLevel->first < bestAskLevel->first) {
                break; // No match possible, spread exists
            }

            // Get the actual orders at the front of the queue for these price levels
            Order& bestBid = bestBidLevel->second.front();
            Order& bestAsk = bestAskLevel->second.front();

            // Determine how many shares can be traded
            int tradeQuantity = min(bestBid.quantity, bestAsk.quantity);
            double tradePrice = bestAsk.price; // Usually executes at the resting limit order price

            cout << "💰 MATCH: Order " << bestBid.id << " bought " << tradeQuantity 
                 << " shares from Order " << bestAsk.id << " at $" << tradePrice << "\n";

            // Deduct the traded quantities
            bestBid.quantity -= tradeQuantity;
            bestAsk.quantity -= tradeQuantity;

            // Remove fully filled orders
            if (bestBid.quantity == 0) {
                bestBidLevel->second.pop_front();
                if (bestBidLevel->second.empty()) bids.erase(bestBidLevel);
            }
            if (bestAsk.quantity == 0) {
                bestAskLevel->second.pop_front();
                if (bestAskLevel->second.empty()) asks.erase(bestAskLevel);
            }
        }
    }

public:
    void addOrder(int id, double price, int quantity, Side side) {
        if (side == Side::BUY) {
            cout << "📥 ADD: BUY Order " << id << " | " << quantity << " shares @ $" << price << "\n";
            bids[price].emplace_back(id, price, quantity, side);
        } else {
            cout << "📥 ADD: SELL Order " << id << " | " << quantity << " shares @ $" << price << "\n";
            asks[price].emplace_back(id, price, quantity, side);
        }
        
        // After adding, immediately try to cross the spread and match
        matchOrder();
    }

    void printBook() {
        cout << "\n========== ORDER BOOK ==========\n";
        cout << "--- ASKS (Sellers) ---\n";
        // Iterate backwards through asks to print highest price at the top
        for (auto it = asks.rbegin(); it != asks.rend(); ++it) {
            int totalVol = 0;
            for (const auto& order : it->second) totalVol += order.quantity;
            cout << "Price: $" << fixed << setprecision(2) << it->first << " | Vol: " << totalVol << "\n";
        }
        
        cout << "---------------------- (Spread)\n";
        
        cout << "--- BIDS (Buyers) ---\n";
        for (const auto& pair : bids) {
            int totalVol = 0;
            for (const auto& order : pair.second) totalVol += order.quantity;
            cout << "Price: $" << fixed << setprecision(2) << pair.first << " | Vol: " << totalVol << "\n";
        }
        cout << "================================\n\n";
    }
};

int main() {
    OrderBook ob;

    // Simulate an initial market state
    ob.addOrder(1, 100.50, 50, Side::SELL);
    ob.addOrder(2, 100.60, 100, Side::SELL);
    ob.addOrder(3, 99.50, 75, Side::BUY);
    ob.addOrder(4, 99.40, 50, Side::BUY);
    
    ob.printBook();

    // Aggressive Buy Order that crosses the spread
    ob.addOrder(5, 100.60, 80, Side::BUY);
    
    ob.printBook();

    return 0;
}