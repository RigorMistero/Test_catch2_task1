#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

struct ListNode
{
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next)
    {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }

public:
    int value;
    ListNode* prev;
    ListNode* next;
};


class List
{
public:
    List()
        : m_head(new ListNode(static_cast<int>(0))), m_size(0),
        m_tail(new ListNode(0, m_head))
    {
    }

    virtual ~List()
    {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }

    unsigned long Size() { return m_size; }

    void PushFront(int value)
    {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value)
    {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    int PopFront()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear()
    {
        auto current = m_head->next;
        while (current != m_tail)
        {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node)
    {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

private:
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};

// Testing Empty()
TEST_CASE("Empty function returns correct state", "[List]")
{
    List list;

    SECTION("Newly created list is empty")
    {
        REQUIRE(list.Empty() == true);
    }

    SECTION("List is not empty after adding elements")
    {
        list.PushBack(1);
        REQUIRE(list.Empty() == false);

        list.PushFront(2);
        REQUIRE(list.Empty() == false);
    }

    SECTION("List becomes empty after removing all elements")
    {
        list.PushBack(1);
        list.PushBack(2);
        list.PopFront();
        list.PopFront();
        REQUIRE(list.Empty() == true);
    }

    SECTION("List is empty after Clear")
    {
        list.PushBack(1);
        list.PushBack(2);
        list.Clear();
        REQUIRE(list.Empty() == true);
    }
}

// Testing Size()
TEST_CASE("Size function returns correct count", "[List]")
{
    List list;

    SECTION("New list has size 0")
    {
        REQUIRE(list.Size() == 0);
    }

    SECTION("Size increases when adding elements")
    {
        list.PushBack(1);
        REQUIRE(list.Size() == 1);

        list.PushBack(2);
        REQUIRE(list.Size() == 2);

        list.PushFront(3);
        REQUIRE(list.Size() == 3);
    }

    SECTION("Size decreases when removing elements")
    {
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        list.PopBack();
        REQUIRE(list.Size() == 2);

        list.PopFront();
        REQUIRE(list.Size() == 1);
    }

    SECTION("Size is 0 after Clear")
    {
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);
        REQUIRE(list.Size() == 3);

        list.Clear();
        REQUIRE(list.Size() == 0);
    }

    SECTION("Size remains consistent with mixed operations")
    {
        REQUIRE(list.Size() == 0);

        list.PushBack(10);
        REQUIRE(list.Size() == 1);

        list.PushFront(20);
        REQUIRE(list.Size() == 2);

        list.PopBack();
        REQUIRE(list.Size() == 1);

        list.PopFront();
        REQUIRE(list.Size() == 0);
    }
}

// Testing Clear()
TEST_CASE("Clear function removes all elements", "[List]")
{
    SECTION("Clear on empty list does nothing")
    {
        List list;
        REQUIRE_NOTHROW(list.Clear());
        REQUIRE(list.Empty() == true);
        REQUIRE(list.Size() == 0);
    }

    SECTION("Clear removes all elements from non-empty list")
    {
        List list;
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        REQUIRE(list.Size() == 3);
        list.Clear();
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }

    SECTION("List can be reused after Clear")
    {
        List list;

        // Первое использование
        list.PushBack(1);
        list.PushBack(2);
        list.Clear();
        REQUIRE(list.Empty() == true);

        // Повторное использование
        list.PushFront(3);
        list.PushBack(4);
        REQUIRE(list.Size() == 2);
        REQUIRE(list.Empty() == false);

        // Проверка значений
        REQUIRE(list.PopFront() == 3);
        REQUIRE(list.PopBack() == 4);
    }

    SECTION("Clear works correctly with large number of elements")
    {
        List list;
        const int NUM_ELEMENTS = 1000;

        for (int i = 0; i < NUM_ELEMENTS; ++i)
        {
            list.PushBack(i);
        }

        REQUIRE(list.Size() == NUM_ELEMENTS);
        list.Clear();
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }

    SECTION("Clear works correctly with PushFront only")
    {
        List list;
        list.PushFront(3);
        list.PushFront(2);
        list.PushFront(1);

        REQUIRE(list.Size() == 3);
        list.Clear();
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }
}
