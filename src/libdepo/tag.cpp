#include <sstream>
#include <algorithm>

#include "tag.h"

using namespace depo::core;

Tag::Tag(std::initializer_list<std::string> tags) : m_tags{tags}
{
}

void Tag::addTag(const std::string& tag)
{
    m_tags.insert(tag);
}


void Tag::addTags(const std::vector<std::string>& tags)
{
    m_tags.insert(tags.begin(), tags.end());
}

bool Tag::tagExist(const std::string& tag) const noexcept
{
    return m_tags.contains(tag);
}

std::string Tag::tagsAsString() const
{
    std::stringstream out;
    std::ranges::for_each(m_tags, [&out](const std::string& tag) { out << tag << "\t"; });
    return out.str();
}
