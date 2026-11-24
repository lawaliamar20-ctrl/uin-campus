#include <print>
#include <vector>

int main()
{
    std::vector<double> notes;
    for (int i{0}; i < 10; ++i) {
        notes.push_back(10.0 + i);
        std::println("taille {:>2}, capacité {:>2}", notes.size(), notes.capacity());
    }
    std::vector<double> copie = notes;
    std::println("Premier élément : {}", copie.front());
    std::println("Dernier élément : {}", copie.back());
    return 0;
}
