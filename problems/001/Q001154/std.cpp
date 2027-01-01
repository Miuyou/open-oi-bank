#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, x;
    cin >> n >> x;
    int games = 0, bye = 0;
    while (n > 1)
    {
        if (n % 2 == 1 && x == n)
            ++bye;
        else
            ++games;
        n = (n + 1) / 2;
        x = (x + 1) / 2;
    }
    cout << games << ' ' << bye;
}
