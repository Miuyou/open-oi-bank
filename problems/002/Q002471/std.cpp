#include <bits/stdc++.h>
using namespace std;
string s;
void solve(int k)
{
    int n = 0, c = 1;
    long long sum = 0;
    for (char ch : s)
    {
        if (ch == '+')
        {
            if (n == c)
            {
                sum += n;
                c *= 2;
            }
            n++;
        }
        else if (n)
        {
            n--;
            if (c > 1 && k * n <= c)
            {
                sum += n;
                c /= 2;
            }
        }
    }
    cout << sum << " " << c << "\n";
}
int main()
{
    int q;
    cin >> q >> s;
    solve(2);
    solve(4);
}
