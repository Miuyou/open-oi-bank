#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, t;
    cin >> s;
    stack<int> a;
    for (char c : s)
    {
        if (c == ')' && !a.empty())
        {
            t.resize(a.top());
            a.pop();
            continue;
        }
        if (c == '(')
            a.push(t.size());
        t += c;
    }
    cout << t.size() << "\n"
         << (t.empty() ? "-" : t);
}
