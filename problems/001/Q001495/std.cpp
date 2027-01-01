#include <bits/stdc++.h>
using namespace std;
long long c[20060];
void write_num(int x);
void write_term(int j)
{
    cout << "2";
    if (j == 1)
        return;
    cout << "(";
    write_num(j);
    cout << ")";
}
void write_num(int x)
{
    if (x == 0)
    {
        cout << "0";
        return;
    }
    bool more = false;
    for (int i = 15; i >= 0; --i)
    {
        if (!(x >> i & 1))
            continue;
        if (more)
            cout << "+";
        write_term(i);
        more = true;
    }
}
int main()
{
    int n, m = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int e, a;
        cin >> e >> a;
        c[e] += a;
        m = max(m, e);
    }
    m += 48;
    for (int i = 0; i <= m; ++i)
    {
        c[i + 1] += c[i] / 2;
        c[i] %= 2;
        ans += c[i];
    }
    cout << ans << "\n";
    for (int i = m; i >= 0; --i)
    {
        if (!c[i])
            continue;
        write_term(i);
        if (--ans)
            cout << "+";
    }
    cout << "\n";
}
