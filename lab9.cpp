#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 

template <typename K, typename T, typename V>
struct GroupInfo {
    K key;          
    int count;      
    T minElem;      
    T maxElem;      
    V sum;          
    double avg;     
};


template <typename T, typename KeyFunc, typename ValFunc>
auto groupStats(T* arr, int n, KeyFunc keyFunc, ValFunc valueFunc) {
    

    using KeyType = decltype(keyFunc(arr[0]));
    using ValType = decltype(valueFunc(arr[0]));

    std::vector<GroupInfo<KeyType, T, ValType>> groups;

    for (int i = 0; i < n; ++i) {
        KeyType currentKey = keyFunc(arr[i]);
        ValType currentValue = valueFunc(arr[i]);

        bool found = false;
        for (int j = 0; j < groups.size(); ++j) {
            if (groups[j].key == currentKey) {
                groups[j].count++;
                groups[j].sum += currentValue;

                if (arr[i] < groups[j].minElem) {
                    groups[j].minElem = arr[i];
                }
                if (groups[j].maxElem < arr[i]) {
                    groups[j].maxElem = arr[i];
                }

                found = true;
                break;
            }
        }

        if (!found) {
            GroupInfo<KeyType, T, ValType> newGroup;
            newGroup.key = currentKey;
            newGroup.count = 1;
            newGroup.minElem = arr[i];
            newGroup.maxElem = arr[i];
            newGroup.sum = currentValue;
            newGroup.avg = 0.0;
            
            groups.push_back(newGroup);
        }
    }

    for (int j = 0; j < groups.size(); ++j) {
        groups[j].avg = static_cast<double>(groups[j].sum) / groups[j].count;
    }

    return groups;
}

template <typename GroupT>
void printGroups(const std::vector<GroupT>& groups) {
    std::cout << "Key\tCount\tMin\tMax\tSum\tAvg" << std::endl;
    for (const auto& g : groups) {
        std::cout << g.key << "\t" 
                  << g.count << "\t" 
                  << g.minElem << "\t" 
                  << g.maxElem << "\t" 
                  << g.sum << "\t" 
                  << std::fixed << std::setprecision(2) << g.avg << std::endl;
    }
    std::cout << "-------------------------------------------" << std::endl;
}



struct Product {
    std::string name;
    double price;
    int quantity;
    
    bool operator<(const Product& other) const {
        return price < other.price;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Product& p) {
        os << p.name << "($" << p.price << ")";
        return os;
    }
};




int main() {
    std::cout << "1. Int array (Key: last digit, Val: x)" << std::endl;
    int arrInt[] = {12, 45, 12, 8, 45, 99, 8};
    int nInt = sizeof(arrInt) / sizeof(arrInt[0]);

    auto groupsInt = groupStats(arrInt, nInt,
        [](int x) { return x % 10; }, 
        [](int x) { return x; }       
    );
    printGroups(groupsInt);

    std::cout << "2. Double array (Key: Interval)" << std::endl;
    double arrDbl[] = {-5.5, 12.0, 3.5, 0.0, 15.2, -1.1, 8.8};
    int nDbl = sizeof(arrDbl) / sizeof(arrDbl[0]);

    auto groupsDbl = groupStats(arrDbl, nDbl,
        [](double x) -> int { 
            if (x < 0) return 0;
            if (x <= 10) return 1;
            return 2; 
        },
        [](double x) { return x; }
    );
    printGroups(groupsDbl);

    std::cout << "3. String array (Key: first char, Val: length)" << std::endl;
    std::string arrStr[] = {"apple", "banana", "apricot", "cherry", "berry"};
    int nStr = sizeof(arrStr) / sizeof(arrStr[0]);

    auto groupsStr = groupStats(arrStr, nStr,
        [](const std::string& s) { return s[0]; }, 
        [](const std::string& s) { return (int)s.length(); } 
    );
    printGroups(groupsStr);


    std::cout << "4. Product array (Key: price category, Val: total cost)" << std::endl;
    Product arrProd[] = {
    {"Laptop", 999.99, 2},
    {"Mouse", 25.50, 5},
    {"Keyboard", 75.00, 3},
    {"Monitor", 350.00, 1},
    {"Cable", 15.99, 10}
    };

    int nProd = sizeof(arrProd) / sizeof(arrProd[0]);

    auto groupsProd = groupStats(arrProd, nProd,
        [](const Product& p) -> std::string {
            if (p.price < 50) return "Budget";
            if (p.price < 200) return "Mid";
            return "Premium";
        },
    [](const Product& p) { return p.price * p.quantity; });
    printGroups(groupsProd);

    return 0;
}
