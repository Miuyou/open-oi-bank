#include <bits/stdc++.h>
using namespace std;
int pos(const string &s)
{
    int n = s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n)
    {
        char x = s[(i + k) % n], y = s[(j + k) % n];
        if (x == y)
        {
            k++;
            continue;
        }
        if (x > y)
        {
            i += k + 1;
            if (i == j)
                i++;
        }
        else
        {
            j += k + 1;
            if (i == j)
                j++;
        }
        k = 0;
    }
    return min(i, j);
}
int main()
{
    string s;
    cin >> s;
    int p = pos(s);
    cout << p + 1 << "\n"
         << s.substr(p) << s.substr(0, p);
}
