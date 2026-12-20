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
