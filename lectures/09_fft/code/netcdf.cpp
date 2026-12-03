#include <netcdf>
#include <vector>
using namespace std;

int main() {
  netCDF::NcFile fs("test.nc", netCDF::NcFile::replace);

  netCDF::NcDim dim_x = fs.addDim("x", 20);
  netCDF::NcDim dim_y = fs.addDim("y", 25);

  netCDF::NcVar data_handle = fs.addVar("u", netCDF::ncDouble, {dim_y, dim_x});
  vector<double> data(20 * 25);
  for (int i = 0; i < 20; i++)
    for (int j = 0; j < 25; j++)
      data[i + 20 * j] = i;
  data_handle.putVar(&data[0]);

  fs.close();
  return 0;
}