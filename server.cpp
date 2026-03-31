#include <array>
#include <boost/asio.hpp>
#include <iostream>
using boost::asio::ip::tcp;
using namespace std;
string make_daytime_string()
{
	time_t now = time(0);
	return ctime(&now);
}
int main()
{
	boost::asio::io_context io;

	tcp::acceptor acceptor(io,tcp::endpoint(tcp::v4(),13));
	
	while(true)
	{
		tcp::socket socket(io);
		acceptor.accept(socket);
		string message = make_daytime_string();
		boost::system::error_code ignored_error;
		boost::asio::write(socket,boost::asio::buffer(message),ignored_error);
	}

	return 0;





}
