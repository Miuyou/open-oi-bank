#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int n, k, l = 0, r = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    nth_element(a + 1, a + k, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        l += a[i] < a[k];
        r += a[i] <= a[k];
    }
    cout << a[k] << " " << l + 1 << " " << r;
}
