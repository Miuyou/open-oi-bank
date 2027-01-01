#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
int main()
{
    string s;
    int q;
    cin >> s >> q;
    int len = s.size(), sum = 0;
    for (int i = 0; i < len; ++i)
    {
        a[i] = s[len - 1 - i] - '0';
        sum += a[i];
    }
    while (q--)
    {
        int p;
        cin >> p;
        while (a[p] == 9)
        {
            a[p] = 0;
            sum -= 9;
            ++p;
        }
        ++a[p];
        ++sum;
        len = max(len, p + 1);
        cout << len << " " << sum << "\n";
    }
}
