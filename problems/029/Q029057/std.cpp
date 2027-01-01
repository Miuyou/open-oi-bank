#include <bits/stdc++.h>
using namespace std;
char s[5010];
int main()
{
    cin >> (s + 1);
    int n = int(strlen(s + 1));
    for (int d = 1; d <= 2; ++d)
    {
        for (int i = 1; i + d <= n; ++i)
        {
            if (s[i] == s[i + d])
            {
                cout << i << " " << i + d << "\n";
                return 0;
            }
        }
    }
    cout << "0 0\n";
}
