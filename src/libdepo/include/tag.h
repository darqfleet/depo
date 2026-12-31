#pragma once
#include <algorithm>
#include <initializer_list>
#include <vector>
#include <string>
#include <sstream>
#include <ranges>
#include <unordered_set>

namespace depo::core
{
    class Tag
    {
    public:
        Tag(std::initializer_list<std::string> tags);
        void addTag(const std::string& tag);
        void addTags(const std::vector<std::string>& tags);
        bool tagExist(const std::string& tag) const noexcept;
        [[nodiscard]] std::string tagsAsString() const;

    private:
        std::unordered_set<std::string> m_tags;
    };
}
