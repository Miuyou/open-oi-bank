#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int trans[5][3] = {{1, 3, -1}, {2, 3, -1}, {-1, 3, 0}, {1, 4, -1}, {1, -1, 0}};
string key = "LRP";
struct Matrix
{
    int a[5][5];
};
Matrix tr[200010];
string s;
Matrix leaf(char c)
{
    Matrix t = {};
    for (int i = 0; i < 5; ++i)
    {
        for (int k = 0; k < 3; ++k)
        {
            int j = trans[i][k];
            if (j >= 0 && (c == '?' || c == key[k]))
                ++t.a[i][j];
        }
    }
    return t;
}
void pull(int p)
{
    auto &a = tr[p * 2].a, &b = tr[p * 2 + 1].a;
    for (int i = 0; i < 5; ++i)
    {
        for (int j = 0; j < 5; ++j)
        {
            long long sum = 0;
            for (int k = 0; k < 5; ++k)
                sum += 1LL * a[i][k] * b[k][j];
            tr[p].a[i][j] = sum % mod;
        }
    }
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = leaf(s[l - 1]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    pull(p);
}
void change(int p, int l, int r, int x, char c)
{
    if (l == r)
    {
        tr[p] = leaf(c);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, c);
    else
        change(p * 2 + 1, mid + 1, r, x, c);
    pull(p);
}
int main()
{
    int n, q;
    cin >> n >> q >> s;
    build(1, 1, n);
    while (q--)
    {
        int x;
        char c;
        cin >> x >> c;
        change(1, 1, n, x, c);
        int ans = 0;
        for (int y : tr[1].a[0])
            ans = (ans + y) % mod;
        cout << ans << "\n";
    }
}
