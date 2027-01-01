#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, keys, left, right;
    cin >> s >> keys;
    if (s != "-")
        right = string(s.rbegin(), s.rend());
    bool insert = false;
    for (char c : keys)
    {
        if (insert)
        {
            if (c == 'E')
                insert = false;
            else
                left += c;
        }
        else if (c == 'i')
            insert = true;
        else if (c == 'h' && !left.empty())
        {
            right += left.back();
            left.pop_back();
        }
        else if (c == 'l' && !right.empty())
        {
            left += right.back();
            right.pop_back();
        }
        else if (c == 'x' && !right.empty())
            right.pop_back();
    }
    if (left.empty() && right.empty())
        cout << '-';
    else
        cout << left << string(right.rbegin(), right.rend());
    cout << '\n'
         << left.size() << ' ' << (insert ? 'I' : 'N');
}
