#include <string>
#include <unordered_map>

// value.second is the number of elements of the tree represented by value.first
using RepMap =
    std::unordered_map<std::string, std::pair<std::string, std::size_t>>;

bool Create(RepMap &rep_map, const std::string &id);
const std::string &Find(RepMap &rep_map, const std::string &id);
void Union(RepMap &rep_map, const std::string &id1, const std::string &id2);
