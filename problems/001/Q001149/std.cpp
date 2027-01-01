#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b;
    long long cnt = 0, sum = 0;
    while (cin >> a >> b && (a || b))
    {
        cnt += a + b;
        sum += a - b;
    }
    cout << cnt << ' ' << sum;
}
