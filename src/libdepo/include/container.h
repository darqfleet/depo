#pragma once
#include <ranges>
#include <vector>

namespace depo::core
{
    template <typename T>
    class BaseContainer
    {
    public:
        BaseContainer(std::initializer_list<T> list)
        {
            m_data.reserve(list.size());
            std::ranges::copy(list, std::back_inserter(m_data));
        }
        void push_back(const T& value)
        {
            m_data.push_back(std::move(value));
        }

        [[nodiscard]] bool exists(const T& exp) const noexcept
        {
            if (!m_data.empty())
            {
                auto it{std::ranges::find_if(m_data, [&exp](const T& value) { return value == exp; })};
                if (it != m_data.cend())
                {
                    return true;
                }
            }
            return false;
        }

        [[nodiscard]] size_t size() const noexcept {return m_data.size();}
        std::vector<T> m_data;
    };
}