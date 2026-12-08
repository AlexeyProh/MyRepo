#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <numeric>
#include <string>


template <typename Iter, typename Predicate>
Iter findIf(Iter first, Iter last, Predicate condition) {
    for (Iter it = first; it != last; ++it) {
        if (condition(*it)) return it;
    }
    return last;
}

template <typename Iter, typename Predicate>
int countIf(Iter first, Iter last, Predicate condition) {
    int n = 0;
    for (Iter it = first; it != last; ++it) {
        if (condition(*it)) ++n;
    }
    return n;
}

template <typename Container>
void print(const std::string& title, const Container& c) {
    std::cout << title;
    for (const auto& x : c) std::cout << x << " ";
    std::cout << "\n";
}

int main() {

    std::list<int> nums;
    nums.push_back(10);
    nums.push_back(20);
    nums.push_back(30);
    nums.push_front(5);
    print("Исходный список: ", nums);

    std::cout << "size = " << nums.size() << ", front = " << nums.front()
              << ", back = " << nums.back() << "\n";

    nums.pop_front();
    nums.pop_back();
    print("После pop_front и pop_back: ", nums);

    nums.push_back(15);
    nums.push_back(10);
    nums.push_back(40);
    nums.push_front(10);
    print("Добавили элементы: ", nums);


    auto it = nums.begin();
    ++it;
    nums.insert(it, 99);                
    print("После insert(99): ", nums);

    it = std::prev(nums.end());
    nums.erase(it);                     
    print("После erase(последний): ", nums);


    std::cout << "\n--- Стандартные алгоритмы ---\n";

    auto f = std::find_if(nums.begin(), nums.end(), [](int x) { return x > 15; });
    if (f != nums.end()) std::cout << "find_if (x > 15): " << *f << "\n";

    std::cout << "count_if (x > 15): "
              << std::count_if(nums.begin(), nums.end(), [](int x) { return x > 15; }) << "\n";

    std::cout << "count (== 10): " << std::count(nums.begin(), nums.end(), 10) << "\n";

    std::cout << "min = " << *std::min_element(nums.begin(), nums.end())
              << ", max = " << *std::max_element(nums.begin(), nums.end()) << "\n";

    std::cout << "sum = " << std::accumulate(nums.begin(), nums.end(), 0) << "\n";

    std::cout << "any_of (x > 50): " << std::boolalpha
              << std::any_of(nums.begin(), nums.end(), [](int x) { return x > 50; })
              << ", all_of (x > 0): "
              << std::all_of(nums.begin(), nums.end(), [](int x) { return x > 0; }) << "\n";

    std::cout << "for_each (x * 2): ";
    std::for_each(nums.begin(), nums.end(), [](int x) { std::cout << x * 2 << " "; });
    std::cout << "\n";

    std::list<int> squares;
    std::transform(nums.begin(), nums.end(), std::back_inserter(squares),
                   [](int x) { return x * x; });
    print("transform (квадраты): ", squares);

    std::list<int> big;
    std::copy_if(nums.begin(), nums.end(), std::back_inserter(big),
                 [](int x) { return x >= 20; });
    print("copy_if (x >= 20): ", big);

    std::cout << "\n--- Методы самого std::list ---\n";

    nums.sort();
    print("sort: ", nums);

    nums.unique();                       
    print("unique: ", nums);

    nums.reverse();
    print("reverse: ", nums);

    nums.remove(99);                  
    print("remove(99): ", nums);

    nums.remove_if([](int x) { return x < 15; });
    print("remove_if (x < 15): ", nums);

    std::list<int> other = {1, 2, 3};
    nums.sort();
    nums.merge(other);                  
    print("merge (с {1,2,3}): ", nums);

    std::list<int> tail = {100, 200};
    nums.splice(nums.end(), tail);       
    print("splice: ", nums);
    std::cout << "tail.size() после splice = " << tail.size() << "\n";


    std::cout << "\n--- Собственные алгоритмы (findIf, countIf) ---\n";

    auto my = findIf(nums.begin(), nums.end(), [](int x) { return x > 15; });
    if (my != nums.end()) std::cout << "findIf (x > 15): " << *my << "\n";
    else std::cout << "findIf: не найдено\n";

    std::cout << "countIf (x > 15): "
              << countIf(nums.begin(), nums.end(), [](int x) { return x > 15; }) << "\n";

    int threshold = 50;                 
    auto my2 = findIf(nums.begin(), nums.end(), [threshold](int x) { return x > threshold; });
    if (my2 != nums.end()) std::cout << "findIf (x > " << threshold << "): " << *my2 << "\n";


    std::cout << "\n    std::list<std::string>    \n";
    std::list<std::string> words;
    words.push_back("first");
    words.push_back("second");
    words.push_front("zero");
    words.push_back("elephant");
    print("Слова: ", words);

    auto w = std::find_if(words.begin(), words.end(),
                          [](const std::string& s) { return s.length() > 5; });
    if (w != words.end()) std::cout << "std::find_if (длина > 5): " << *w << "\n";

    auto w2 = findIf(words.begin(), words.end(),
                     [](const std::string& s) { return s.length() > 6; });
    if (w2 != words.end()) std::cout << "findIf (длина > 6): " << *w2 << "\n";

    std::cout << "countIf (длина > 5): "
              << countIf(words.begin(), words.end(),
                         [](const std::string& s) { return s.length() > 5; }) << "\n";

    words.sort();
    print("sort (по алфавиту): ", words);

    words.sort([](const std::string& a, const std::string& b) {
        return a.length() < b.length();
    });
    print("sort (по длине): ", words);

}