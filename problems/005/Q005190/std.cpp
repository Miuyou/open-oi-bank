#include <bits/stdc++.h>
using namespace std;
long long a[200010];
set<int> s;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        s.insert(i), a[i] = -1;
    while (q--)
    {
        int op;
        long long x;
        cin >> op >> x;
        if (op == 1)
        {
            if (s.empty())
            {
                puts("-1");
                continue;
            }
            auto it = s.lower_bound(x % n);
            if (it == s.end())
                it = s.begin();
            a[*it] = x;
            cout << *it << "\n";
            s.erase(it);
        }
        else if (op == 2)
        {
            a[x] = -1;
            s.insert(x);
        }
        else
            cout << a[x] << "\n";
    }
}
