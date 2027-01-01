#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], ans[N], pos[N];
vector<int> v[N];
void down(int p, int n)
{
    while (p * 2 <= n)
    {
        int j = p * 2;
        if (j < n && a[j + 1] > a[j])
            j++;
        if (a[p] >= a[j])
            break;
        swap(a[p], a[j]);
        p = j;
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int t;
        scanf("%d%d", &t, &pos[i]);
        v[t].push_back(i);
    }
    for (int i = n / 2; i; --i)
        down(i, n);
    for (int i = 0; i < n; ++i)
    {
        if (i)
        {
            swap(a[1], a[n - i + 1]);
            down(1, n - i);
        }
        for (int j : v[i])
            ans[j] = a[pos[j]];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
