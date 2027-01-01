#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int highbit[N], len[N], e[N];
long long pre[N];
int term(int j)
{
    return j == 1 ? 1 : 3 + len[j];
}
char getnum(int x, int k);
char getterm(int j, int k)
{
    if (k == 1)
        return '2';
    if (k == 2)
        return '(';
    if (k == term(j))
        return ')';
    return getnum(j, k - 2);
}
char getnum(int x, int k)
{
    if (x == 0)
        return '0';
    int j = highbit[x], m = term(j);
    if (k <= m)
        return getterm(j, k);
    if (k == m + 1)
        return '+';
    return getnum(x - (1 << j), k - m - 1);
}
int main()
{
    string a;
    int q;
    cin >> a >> q;
    int n = a.size(), cnt = 0;
    len[0] = 1;
    for (int i = 1; i < n; ++i)
    {
        if (i > 1)
            highbit[i] = highbit[i / 2] + 1;
        int j = highbit[i], y = i - (1 << j);
        len[i] = term(j) + (y ? 1 + len[y] : 0);
    }
    for (int i = 0; i < n; ++i)
    {
        if (a[i] == '0')
            continue;
        e[++cnt] = n - i - 1;
        pre[cnt] = pre[cnt - 1] + (cnt > 1) + term(e[cnt]);
    }
    cout << pre[cnt] << "\n";
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        if (k > pre[cnt])
        {
            puts("-");
            continue;
        }
        int p = lower_bound(pre + 1, pre + cnt + 1, k) - pre;
        int t = k - pre[p - 1] - (p > 1);
        printf("%c\n", t ? getterm(e[p], t) : '+');
    }
}
