#include <bits/stdc++.h>
using namespace std;
long long val[400005], sum;
int cur[200005], id[200005], pre[200005], cnt[400005], top, tot;

void linkTo(int i, int v)
{
    int u = cur[i];
    sum += val[v] - val[u];
    --cnt[u];
    ++cnt[v];
    cur[i] = v;
}
int main()
{
    int n, q;
    cin >> n >> q;
    tot = n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> val[i];
        cur[i] = i;
        cnt[i] = 1;
        sum += val[i];
    }
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'E')
        {
            linkTo(id[top], pre[top]);
            --top;
        }
        else if (op == 'A')
        {
            int i, d;
            cin >> i >> d;
            int v = cur[i];
            val[v] += d;
            sum += 1LL * d * cnt[v];
        }
        else
        {
            int i, j;
            cin >> i >> j;
            id[++top] = i;
            pre[top] = cur[i];
            int v = cur[j];
            if (op == 'V')
            {
                val[++tot] = val[v];
                v = tot;
            }
            linkTo(i, v);
        }
        cout << sum << '\n';
    }
}
