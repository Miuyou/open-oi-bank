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
    int i = 1;
    for (int j = n / 2 + 1; j <= n && i <= n / 2; ++j)
        if (a[j] - a[i] >= d)
            ++i;
    cout << i - 1;
}
