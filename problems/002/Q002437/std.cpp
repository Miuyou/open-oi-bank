#include <bits/stdc++.h>
using namespace std;
long long readTime()
{
    string name;
    long long a, b, c;
    char x, y, z;
    cin >> name >> a >> x >> b >> y >> c >> z;
    return 60000 * a + 1000 * b + c;
}
int main()
{
    long long real = readTime();
    long long cpu = readTime();
    cpu += readTime();
    cout << cpu << ' ' << cpu * 1000 / real;
}
