#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    int n, top = 0, now = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        while (now < x)
            a[++top] = ++now;
        ans = max(ans, top);
        if (!top || a[top] != x)
        {
            cout << -1;
            return 0;
        }
        top--;
    }
    cout << ans;
}
