#include <bits/stdc++.h>
using namespace std;
const int N = 3005;
const long long inf = 1LL << 60;
struct Node
{
    long long w, s;
} a[N];
long long f[N];
bool cmp(Node x, Node y)
{
    return x.w + x.s < y.w + y.s;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].w >> a[i].s;
    sort(a + 1, a + n + 1, cmp);
    fill(f + 1, f + n + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i - 1; j >= 0; --j)
        {
            if (f[j] <= a[i].s)
                f[j + 1] = min(f[j + 1], f[j] + a[i].w);
        }
    }
    int k = n;
    while (f[k] == inf)
        --k;
    cout << k << " " << f[k];
}
