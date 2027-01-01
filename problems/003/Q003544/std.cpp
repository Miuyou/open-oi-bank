#include <bits/stdc++.h>
using namespace std;
struct block
{
    string s;
    int cnt[26] = {};
    block(string t) : s(t)
    {
        for (char c : s)
            cnt[c - 'a']++;
    }
};
list<block> a;
int B;
void insert(int p, char c)
{
    for (auto it = a.begin(); it != a.end(); ++it)
    {
        int n = it->s.size();
        if (p > n)
        {
            p -= n;
            continue;
        }
        it->s.insert(it->s.begin() + p, c);
        it->cnt[c - 'a']++;
        if (n + 1 == 2 * B)
        {
            a.emplace(next(it), it->s.substr(B));
            it->s.resize(B);
            *it = block(it->s);
        }
        return;
    }
}
int query(char c, int k)
{
    int p = 0;
    for (auto &b : a)
    {
        int v = b.cnt[c - 'a'];
        if (v < k)
        {
            k -= v;
            p += b.s.size();
            continue;
        }
        for (char x : b.s)
        {
            p++;
            if (x == c && !--k)
                return p;
        }
    }
    return 0;
}
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    B = sqrt(n + q);
    for (int i = 0; i < n; i += B)
        a.emplace_back(s.substr(i, B));
    while (q--)
    {
        int op, x;
        char c;
        cin >> op;
        if (op == 1)
        {
            cin >> x >> c;
            insert(x, c);
        }
        else
        {
            cin >> c >> x;
            cout << query(c, x) << "\n";
        }
    }
}
