#include <bits/stdc++.h>
using namespace std;
int n, a[500010];
long long sum;
long long near_sum(int i)
{
    long long s = 0;
    if (i > 1)
        s += abs(a[i] - a[i - 1]);
    if (i < n)
        s += abs(a[i] - a[i + 1]);
    return s;
}
void change(int i, int x)
{
    sum -= near_sum(i);
    a[i] = x;
    sum += near_sum(i);
}
int pos[500010], old[500010], mark[500010];
int main()
{
    int q, t = 0, m = 0;
    scanf("%d%d", &n, &q);
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            int i, x;
            scanf("%d%d", &i, &x);
            pos[++t] = i;
            old[t] = a[i];
            change(i, x);
        }
        else if (op == 2)
            mark[++m] = t;
        else if (m)
        {
            if (op == 3)
                while (t > mark[m])
                {
                    change(pos[t], old[t]);
                    t--;
                }
            m--;
        }
        printf("%lld\n", sum);
    }
}
