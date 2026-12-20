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
