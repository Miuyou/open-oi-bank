#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
set<int> a[26];
int n, c[N];
int kth(int k)
{
    int p = 0;
    for (int i = 1 << 17; i; i >>= 1)
        if (p + i <= n && c[p + i] < k)
        {
            p += i;
            k -= c[p];
        }
    return p + 1;
}
int main()
{
    int q;
    string s;
    cin >> n >> q >> s;
    for (int i = 1; i <= n; ++i)
    {
        a[s[i - 1] - 'a'].insert(i);
        c[i] = i & -i;
    }
    int t = n;
    while (q--)
    {
        int l, r;
        char ch;
        cin >> l >> r >> ch;
        l = kth(l);
        r = kth(r);
        auto &v = a[ch - 'a'];
        auto it = v.lower_bound(l);
        while (it != v.end() && *it <= r)
        {
            int x = *it;
            s[x - 1] = '-';
            --t;
            for (int i = x; i <= n; i += i & -i)
                --c[i];
            it = v.erase(it);
        }
        printf("%d\n", t);
    }
    if (!t)
        cout << "-";
    else
        for (char x : s)
            if (x != '-')
                putchar(x);
}
