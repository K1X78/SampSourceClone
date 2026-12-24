// Small blocking HTTP/1.0 client on top of Winsock.
#pragma once

enum HttpMethod
{
	HttpGet = 1,
	HttpPost = 2,
	HttpHead = 3
};

enum HttpError
{
	HttpOk = 0,
	HttpHostNotFound = 1,
	HttpNoSocket = 2,
	HttpConnectFailed = 3,
	HttpSendFailed = 4,
	HttpTooLarge = 5,
	HttpBadReply = 6
};

enum HttpContent
{
	HttpContentOther = 0,
	HttpContentPlain = 1,
	HttpContentHtml = 2
};

#pragma pack(push, 1)

struct HttpRequest
{
	unsigned short port;   // 0x00
	int method;            // 0x02
	char* host;            // 0x06
	char* path;            // 0x0a
	char* body;            // 0x0e, only set for HttpPost
	char* referer;         // 0x12
};

struct HttpReply
{
	char* header;          // 0x00
	char* body;            // 0x04
	int headerSize;        // 0x08
	int bodySize;          // 0x0c
	int status;            // 0x10
	int content;           // 0x14, HttpContent
};

class HttpClient
{
public:
	HttpClient();
	~HttpClient();

	// Runs one request and returns an HttpError. `body` is only used by HttpPost.
	int request(int method, char* url, char* body, char* referer);

	// Copies the value of a reply header; `name` is upper case and ends in ':'.
	bool readHeader(char* name, char* out, int outSize);

private:
	void closeConnection();
	bool sendText(char* text);
	int receive(char* buffer, int size);
	void prepare(int method, char* url, char* body, char* referer);
	void readReply();
	bool connectTo(char* host, int port);
	void run();

	int connection;        // 0x00
	HttpRequest outgoing;  // 0x04
public:
	HttpReply reply;       // 0x1a
private:
	int error;             // 0x32, HttpError
};

#pragma pack(pop)
