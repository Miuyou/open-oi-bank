#include <bits/stdc++.h>
using namespace std;
int score(int a, int b)
{
    if (a == b)
        return 5;
    if (abs(a - b) <= 2)
        return 2;
    return 0;
}
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        ans += score(a, b);
    }
    cout << ans;
}
