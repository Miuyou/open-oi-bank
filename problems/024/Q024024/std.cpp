#include <bits/stdc++.h>
using namespace std;
set<int> s;
void add(int x)
{
    while (s.erase(x))
        ++x;
    s.insert(x);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (!s.empty() && *s.begin() < x)
        {
            while (!s.empty() && *s.begin() < x)
                s.erase(s.begin());
            add(x);
        }
        add(x);
    }
    cout << *s.rbegin() + (s.size() > 1);
}
