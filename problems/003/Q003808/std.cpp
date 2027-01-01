#include <bits/stdc++.h>
using namespace std;
const int N = 500005;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int pw[N];
void powers(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        int x = i / lp[i];
        pw[i] = lp[i];
        if (lp[x] == lp[i])
            pw[i] *= pw[x];
    }
}
int sig[N];
void prepare(int n)
{
    sieve(n);
    powers(n);
    sig[1] = 1;
    for (int i = 2; i <= n; ++i)
        sig[i] = sig[i / lp[i]] + pw[i] * sig[i / pw[i]];
}
int nxt[N], state[N], pos[N], step[N], len[N], path[N];
void walk(int x)
{
    int k = 0;
    while (!state[x])
    {
        state[x] = 1;
        path[++k] = x;
        pos[x] = k;
        x = nxt[x];
    }
    if (state[x] == 1)
    {
        int first = pos[x];
        for (int i = first; i <= k; ++i)
        {
            int u = path[i];
            len[u] = k - first + 1;
            state[u] = 2;
        }
        k = first - 1;
    }
    while (k)
    {
        int u = path[k--];
        step[u] = step[nxt[u]] + 1;
        len[u] = len[nxt[u]];
        state[u] = 2;
    }
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    prepare(n);
    state[0] = 2;
    for (int i = 1; i <= n; ++i)
        if (sig[i] - i <= n)
            nxt[i] = sig[i] - i;
    for (int i = 1; i <= n; ++i)
        if (!state[i])
            walk(i);
    while (q--)
    {
        int x;
        scanf("%d", &x);
        printf("%d %d\n", step[x], len[x]);
    }
}
