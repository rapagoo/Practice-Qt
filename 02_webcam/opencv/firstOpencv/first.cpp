#include <opencv2/highgui.hpp>
using namespace::cv;
int main(void)
{
//	Mat image(300, 400, CV_8UC3, Scalar(0,255,0));
	Mat image(300, 400, CV_8UC1, Scalar(200));
	namedWindow("Image View", WINDOW_NORMAL);
	imshow("Image View", image);
	waitKey(0);
	return 0;
}
