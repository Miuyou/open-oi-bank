#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, s = 0;
    cin >> q;
    map<int, int> cnt;
    multiset<int> sizes;
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'Q')
        {
            int a = sizes.empty() ? 0 : *sizes.rbegin();
            cout << min(s / 2, s - a) << "\n";
            continue;
        }
        int c;
        cin >> c;
        if (op == 'D' && !cnt.count(c))
            continue;
        int old = cnt[c], d = op == 'A' ? 1 : -1;
        if (old)
            sizes.erase(sizes.find(old));
        s += d;
        if (old + d)
        {
            cnt[c] = old + d;
            sizes.insert(old + d);
        }
        else
            cnt.erase(c);
    }
}
