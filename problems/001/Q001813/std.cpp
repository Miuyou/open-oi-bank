#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N], d[N];
bool on[N];
vector<int> v[N];
long long ans;
void removeEdge(int i)
{
    if (!on[i])
        return;
    on[i] = false;
    ans -= --d[a[i]];
    ans -= --d[b[i]];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        int x;
        scanf(" %c%d", &c, &x);
        if (c == 'A')
        {
            int y;
            scanf("%d", &y);
            a[i] = x;
            b[i] = y;
            on[i] = true;
            v[x].push_back(i);
            v[y].push_back(i);
            ans += d[x]++;
            ans += d[y]++;
        }
        else if (c == 'D')
        {
            removeEdge(x);
        }
        else
        {
            for (int j : v[x])
                removeEdge(j);
            v[x].clear();
        }
        printf("%lld\n", ans);
    }
}
