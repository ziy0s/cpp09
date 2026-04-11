# Jacobsthal

# Ford-Johnson


# Questions

🧠 Algorithmic & Structural Depth (ex02)

    1 - Why does Ford-Johnson require std::lower_bound to run in O(log N) time, and what exactly happens internally when you pass it a std::list iterator instead of a std::vector iterator? How does this break the algorithm’s theoretical comparison bound?

    2 - The Jacobsthal sequence dictates group sizes, but why must losers be inserted in reverse order within each group? Trace what happens to the sorted array’s size after each insertion and explain how reverse ordering keeps binary search near 2^k - 1.

    3 - If you implement Ford-Johnson iteratively instead of recursively, how would you track the winners/losers pairs across multiple levels without using extra stacks or breaking the pairing metadata?

🔍 STL Mechanics & Iterator Behavior

    4 - std::map::upper_bound(date) returns the first key > target. If you call --it when it == map.begin(), it’s undefined behavior. How do you guarantee safe fallback for dates before the first CSV entry without relying on implementation-defined iterator arithmetic?

    5 - During ex02’s binary insertion phase, std::vector::insert() invalidates all iterators after the insertion point. How does your loop safely call std::lower_bound() followed by insert() repeatedly without causing undefined behavior or degrading to O(N²) shifts?

    6 - In ex01, if the input contains "  3   4  +  ", how does std::istringstream >> token actually parse it? What happens if the string contains "3 4+" (no space before +)? How does this relate to the subject’s "numbers < 10" constraint?

⚙️ C++98 Constraints & Design Patterns

    7 - The subject requires Orthodox Canonical Form. Why is a custom copy constructor and assignment operator mandatory for PmergeMe even if your class only holds std::vector and std::deque? When would the compiler-generated versions fail you in this module?

    8 - C++98 lacks auto, emplace, and nullptr. Why is std::make_pair preferred over direct std::pair<std::string, float>(date, price) construction when inserting into a std::map? What hidden copy/move overhead does it avoid in C++98?

    9 - You cannot use printf, scanf, or C++11 string methods. How would you implement a robust, locale-independent float parser for ex00 that rejects "1e2", "3.14.5", "-0.5", and "" using only std::istringstream and stream state flags (failbit, eofbit)?

⏱️ Performance, Timing & Evaluator Traps

    10 - The subject says: "time used to perform all your operations, both the sorting part and the data management part." If you start gettimeofday() after parsing argv into containers, are you violating the requirement? How does container construction + argument parsing time affect your vector vs deque timing comparison?

    11 - Both std::vector and std::deque provide Random Access Iterators, yet the evaluator expects a measurable timing difference. What memory allocation strategy causes deque to behave differently under Ford-Johnson insertion, and why does this matter for cache locality vs. allocation overhead?

🚨 Error Handling & Edge Cases

    12 - In ex00, if the CSV rate is 0.3 and input value is 1000, the result is 300. If you output 300.00 but the subject example shows 300, will the evaluator fail you? How does 42 actually grade floating-point output, and what’s the safest precision strategy that passes both peers and automated checks?