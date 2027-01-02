#include <sstream>
#include <algorithm>

#include "tag_manager.h"

using namespace depo::core;

TagManager::TagManager(std::initializer_list<std::string> tags) : m_tags{tags}
{
}

void TagManager::addTag(const std::string& tag)
{
    m_tags.insert(tag);
}


void TagManager::addTags(const std::vector<std::string>& tags)
{
    m_tags.insert(tags.begin(), tags.end());
}

void TagManager::addTags(const TagManager& tag_manager)
{
    m_tags.insert(tag_manager.tagsData().begin(), tag_manager.tagsData().end());
}

bool TagManager::tagExists(const std::string& tag) const noexcept
{
    return m_tags.contains(tag);
}

std::string TagManager::tagsAsString() const
{
    std::stringstream out;
    std::ranges::for_each(m_tags, [&out](const std::string& tag) { out << tag << "\t"; });
    return out.str();
}
