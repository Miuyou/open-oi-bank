#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int p = 1;
    for (int i = 1; i <= n; ++i)
        if (a[i] - a[p] >= d)
            ++p;
    cout << n - p + 1;
}
