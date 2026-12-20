#include <iomanip>
#include <iostream>
#include <list>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;


struct SimulationResult{
    string policyName;
    int capacity = 0;
    int totalAccess = 0;
    int hit = 0;
    int miss = 0;

    double hitRate() const{
        return totalAccess == 0 ? 0.0 : (100.0 * hit) / totalAccess;
    }

    double missRate() const{
        return totalAccess == 0 ? 0.0 : (100.0 * miss) / totalAccess;
    }
};

class CachePolicy{
    public:
    virtual ~CachePolicy() = default;
    virtual string name() const = 0;
    virtual bool access(int page) = 0;
    virtual vector<int> contents() const = 0;
};

class FifoCache: public CachePolicy{
    private:
    int capacity_;
    list<int> order_;
    unordered_map<int, list<int>::iterator> map_;

    public:
    explicit FifoCache(int capacity) : capacity_(capacity) {}
    string name() const override{
        return "FIFO";
    }

    bool access(int page) override{
        if(capacity_ <= 0){
            return false;
        }
        auto it = map_.find(page);
        if(it != map_.end()){
            return true;
        }

        if(static_cast<int>(order_.size()) == capacity_){
            int oldest = order_.front();
            order_.pop_front();
            map_.erase(oldest);
        }

        order_.push_back(page);
        map_[page] = prev(order_.end());
        return false;
    }

    vector<int> contents() const override{
        return vector<int>(order_.begin(),order_.end());
    }
};

class LruCache: public CachePolicy{
    private:
    int capacity_;
    list<int> recency_;
    unordered_map<int, list<int>::iterator> map_;

    public:
    explicit LruCache(int capacity) : capacity_(capacity) {}

    string name() const override { 
        return "LRU"; 
    }

    bool access(int page) override {
        if (capacity_ <= 0) return false;

        auto it = map_.find(page);
        if (it != map_.end()) {
            recency_.splice(recency_.begin(), recency_, it->second);
            return true;
        }

        if (static_cast<int>(recency_.size()) == capacity_) {
            int lruPage = recency_.back();
            recency_.pop_back();
            map_.erase(lruPage);
        }

        recency_.push_front(page);
        map_[page] = recency_.begin();
        return false;
    }

SimulationResult simulate(CachePolicy& cache, int capacity,const vector<int>& trace, bool verbose = true) {
    SimulationResult res;
    res.policyName = cache.name();
    res.capacity = capacity;
    res.totalAccess = static_cast<int>(trace.size());

    if (verbose) {
        std::cout << "\n=== Trace (" << cache.name() << ", capacity=" << capacity << ") ===\n";
    }

    for (size_t i = 0; i < trace.size(); ++i) {
        int page = trace[i];
        bool isHit = cache.access(page);
        if (isHit) {
            ++res.hit;
        } else {
            ++res.miss;
        }

        if (verbose) {
            cout << "Step " << setw(2) << (i + 1)
                      << " | Access " << setw(3) << page
                      << " | " << (isHit ? "HIT " : "MISS")
                      << " | Cache: [";
            auto items = cache.contents();
            for (size_t j = 0; j < items.size(); ++j) {
                if (j > 0) cout << ", ";
                cout << items[j];
            }
            cout << "]\n";
        }
    }

    return res;
}


    vector<int> contents() const override {
        return vector<int>(recency_.begin(), recency_.end());
    }
};

void printComparisonTable(const vector<SimulationResult>& results) {
    cout << "\n================ Comparison Summary ================\n";
    cout << left << setw(10) << "Policy"
              << right << setw(10) << "Capacity"
              << setw(10) << "Accesses"
              << setw(8) << "Hits"
              << setw(9) << "Misses"
              << setw(12) << "Hit Rate"
              << setw(12) << "Miss Rate\n";
    cout << string(71, '-') << "\n";

    cout << fixed << setprecision(2);
    for (const auto& r : results) {
        cout << left << setw(10) << r.policyName
                  << right << setw(10) << r.capacity
                  << setw(10) << r.totalAccess
                  << setw(8) << r.hit
                  << setw(9) << r.miss
                  << setw(11) << r.hitRate() << "%"
                  << setw(11) << r.missRate() << "%\n";
    }
}

int main() {
    int capacity = 3;
    vector<int> trace = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};

    vector<std::unique_ptr<CachePolicy>> policies;
    policies.push_back(make_unique<FifoCache>(capacity));
    policies.push_back(make_unique<LruCache>(capacity));

    vector<SimulationResult> results;
    for (auto& policy : policies) {
        results.push_back(simulate(*policy, capacity, trace,true));
    }

    printComparisonTable(results);

    const SimulationResult* best = &results.front();
    for (const auto& r : results) {
        if (r.hitRate() > best->hitRate()) {
            best = &r;
        }
    }
    cout << "\nBest policy on this trace: " << best->policyName
              << " (" << best->hitRate() << "% hit rate)\n";

    return 0;
}
