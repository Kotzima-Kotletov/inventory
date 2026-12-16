#include<vector>
#include<iostream>
#include<string>
#include<functional>
#include<memory>
#include<algorithm>
#include<iterator>


struct Item{
    std::string name;
    int quantity;

};


class Inventory{

private:

    std::vector<Item> items_;

public:

    void add(const std::string& name, int quant){
        for(auto& i : items_){
            if(i.name == name){
                i.quantity += quant;
                return;
            }
        }
        items_.push_back({name, quant});


    }

    int total() const {
        int total = 0;
        for(const auto& item : items_){
            total += item.quantity;
        }
        return total;
    }

    void print() const {
        
        for(const auto& item : items_){
            const auto& [n, q] = item;
            std::cout << n << " " << q << " \n";
        }
        
    }

    std::vector<Item> filter_by(const std::function<bool(const Item&)>& pred) const {
        
        std::vector<Item> result;
        std::copy_if(items_.begin(), items_.end(), std::back_inserter(result), pred);
        return result;        
    }

    void sort_by_quantity_desc(){

        auto pred = [](const Item& a, const Item& b){
            return a.quantity > b.quantity;
        };
        std::sort(items_.begin(), items_.end(), pred);
    }

    const Item* find(const std::string& name) const {
        auto it = std::find_if(items_.begin(), items_.end(), [name](const Item& a){
            return a.name == name;
        });
        if(it == items_.end()){
            return nullptr;
        } 
        return &(*it);
    }




};


int main(){

    Inventory inv;

    inv.add("apple", 5);
    inv.add("banana", 2);
    inv.add("apple", 2);


    inv.print();


    std::cout << "total " << inv.total() << "\n";

    std::function<bool(const Item&)> pred = [] (const Item& it) {
        return it.quantity > 4;
    };

    auto big = inv.filter_by(pred);

    std::cout << "Получено\n";
    for(Item& it : big){
        auto& [n ,q] = it;

        std::cout << n << " -> " << q << "\n";
    } 

    inv.sort_by_quantity_desc();
    inv.print();

    const Item* p = inv.find("banana");
    if(p){
        std::cout << "Найдено " << p->quantity << "\n";
    } else {
        std::cout << "Не найдено\n";
    }

    auto inv_ptr = std::make_unique<Inventory>();

    inv_ptr->add("orange", 5);

    std::cout << "total " << inv_ptr->total() << "\n";

    return 0;

}