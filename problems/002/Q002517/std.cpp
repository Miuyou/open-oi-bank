#include <bits/stdc++.h>
using namespace std;
int a[1000010], b[1000010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    nth_element(b + 1, b + k, b + n + 1);
    int x = b[k], y = *min_element(b + k + 1, b + n + 1);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i] <= x ? y : x, i == n ? '\n' : ' ');
}
