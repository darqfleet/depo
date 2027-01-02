#pragma once
#include <initializer_list>
#include <vector>
#include <string>
#include <ranges>
#include <unordered_set>

#include <bsoncxx/builder/basic/array.hpp>

namespace depo::core
{
    class TagManager
    {
    public:
        TagManager() = default;
        TagManager(std::initializer_list<std::string> tags);
        void addTag(const std::string& tag);
        void addTags(const std::vector<std::string>& tags);
        void addTags(const TagManager& tag_manager);
        bool tagExists(const std::string& tag) const noexcept;
        [[nodiscard]] std::string tagsAsString() const;
        const std::unordered_set<std::string>& tagsData() const {return m_tags;}
    private:
        std::unordered_set<std::string> m_tags;
    };

}
