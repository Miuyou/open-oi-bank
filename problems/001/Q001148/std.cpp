#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, cnt = 0;
    long long sum = 0;
    while (cin >> a >> b)
    {
        ++cnt;
        sum += abs(a - b);
    }
    cout << cnt << ' ' << sum;
}
