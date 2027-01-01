#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
struct node
{
    int p, c, t;
} a[N];
int col;
long long len, ans;
void put(int c, int s)
{
    if (!s)
        return;
    if (c != col)
    {
        ans += len * (len + 1) / 2;
        len = 0;
        col = c;
    }
    len += s;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> a[i].p >> a[i].c;
        a[i].t = i;
    }
    sort(a + 1, a + q + 1, [](node x, node y)
         {
        if(x.p!=y.p)return x.p<y.p;
        return x.t<y.t; });
    int u = 0;
    for (int i = 1; i <= q;)
    {
        int j = i + 1;
        while (j <= q && a[j].p == a[i].p)
            ++j;
        int v = a[i].p;
        put(0, v - u - 1);
        put(a[j - 1].c, 1);
        u = v;
        i = j;
    }
    put(0, n - u);
    cout << ans + len * (len + 1) / 2;
}
