#include <bits/stdc++.h>
using namespace std;
map<int, int> a;
set<int> bad;
void check(map<int, int>::iterator it)
{
    auto j = next(it);
    int x = it->first;
    if (j != a.end() && it->second >= j->second)
        bad.insert(x);
    else
        bad.erase(x);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int op, x, y;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d", &x, &y);
            a[x] = y;
            auto it = a.find(x);
            check(it);
            if (it != a.begin())
                check(prev(it));
        }
        else if (op == 2)
        {
            scanf("%d", &x);
            auto it = a.find(x);
            if (it == a.end())
                continue;
            bad.erase(x);
            it = a.erase(it);
            if (it != a.begin())
                check(prev(it));
        }
        else if (bad.empty())
            puts("0 0 0");
        else
        {
            x = *bad.begin();
            printf("%d %d %d\n", (int)bad.size(), x, a.upper_bound(x)->first);
        }
    }
}
