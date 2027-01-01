#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, q;
    cin >> m >> q;
    set<int> a;
    while (q--)
    {
        char c;
        int x;
        cin >> c >> x;
        if (c == 'F')
            a.insert(x);
        else if (a.empty())
            puts("0");
        else
        {
            auto it = a.lower_bound(x);
            if (it == a.end())
                it = a.begin();
            printf("%d\n", *it);
            a.erase(it);
        }
    }
}
