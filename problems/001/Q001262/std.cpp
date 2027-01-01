#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int cnt = 0, tail = 0;
    bool flag = true;
    do
    {
        if (n % 10 == 0)
        {
            ++cnt;
            if (flag)
                ++tail;
        }
        else
            flag = false;
        n /= 10;
    } while (n);
    cout << cnt << ' ' << tail;
}
