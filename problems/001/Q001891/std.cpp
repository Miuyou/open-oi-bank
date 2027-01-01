#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, g = 0, cnt = 0;
    long long sum = 0;
    cin >> n;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        g = gcd(g, x);
        sum += x;
        if (x)
            ++cnt;
    }
    cout << g << ' ' << sum / g - cnt;
}
