#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int a[N], b[N], k = 1, tot;
void work(int l, int r)
{
    if (k > n || a[k] <= l || a[k] >= r)
        return;
    int x = a[k++];
    work(l, x);
    work(x, r);
    b[++tot] = x;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    work(0, n + 1);
    if (tot < n)
    {
        puts("-1");
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", b[i]);
}
