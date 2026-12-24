#include <windows.h>
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "http.h"
#include "text_util.h"

#define USER_AGENT "SAMP/0.2.0"
#define COMMON_HEADERS " %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\n"
#define GET_FORMAT "GET" COMMON_HEADERS "\r\n"
#define HEAD_FORMAT "HEAD" COMMON_HEADERS "\r\n"
#define POST_FORMAT "POST" COMMON_HEADERS \
	"Content-type: application/x-www-form-urlencoded\r\nContent-length: %u\r\n\r\n%s"

// Space a request needs besides its variable text: the format without its
// two-character placeholders, the agent name and the terminator.
#define FIXED_SIZE(format, placeholders) (sizeof(format) - 2 * (placeholders) + sizeof(USER_AGENT) - 1)

const int receiveChunk = 4096;
const int largestReply = 500000;
const int lengthDigits = 12;
const int httpTag = 0x50545448; // "HTTP" read as a little-endian int

// 0x00002310
HttpClient::HttpClient()
{
	WSADATA startup;

	memset(&outgoing, 0, sizeof(outgoing));
	memset(&reply, 0, sizeof(reply));
	error = HttpOk;
	connection = -1;
	WSAStartup(MAKEWORD(2, 2), &startup);
}

// 0x00002370
HttpClient::~HttpClient()
{
	if (outgoing.path)
		free(outgoing.path);
	if (outgoing.host)
		free(outgoing.host);
	if (outgoing.referer)
		free(outgoing.referer);
	if (outgoing.method == HttpPost && outgoing.body)
		free(outgoing.body);
	if (reply.header)
		free(reply.header);
	if (reply.body)
		free(reply.body);
	WSACleanup();
}

// 0x000023E0
bool HttpClient::readHeader(char* name, char* out, int outSize)
{
	int nameLength = strlen(name);
	char* value = findNoCase(reply.header, name);
	if (!value)
		return false;

	value += nameLength + 1;
	char* end = strchr(value, '\n');
	if (!end)
		end = reply.header + strlen(reply.header);

	int length = end - value;
	if (outSize < length)
		return false;
	memcpy(out, value, length);
	out[length] = 0;
	return true;
}

// 0x00002470
void HttpClient::closeConnection()
{
	closesocket(connection);
}

// 0x00002480
bool HttpClient::sendText(char* text)
{
	if (send(connection, text, strlen(text), 0) < 0)
	{
		error = HttpSendFailed;
		return false;
	}
	return true;
}

// 0x000024C0
int HttpClient::receive(char* buffer, int size)
{
	return recv(connection, buffer, size, 0);
}

// 0x000024E0
void HttpClient::prepare(int method, char* url, char* body, char* referer)
{
	// Extra room because a missing '/' may be added below.
	char* address = (char*)malloc(strlen(url) + 256);
	strcpy(address, url);

	outgoing.method = method;
	outgoing.referer = (char*)malloc(strlen(referer) + 1);
	strcpy(outgoing.referer, referer);
	if (method == HttpPost)
	{
		outgoing.body = (char*)malloc(strlen(body) + 1);
		strcpy(outgoing.body, body);
	}

	char* slash = strchr(address, '/');
	if (!slash)
	{
		strcat(address, "/");
		slash = strchr(address, '/');
	}

	int hostLength = slash - address;
	outgoing.host = (char*)malloc(hostLength + 1);
	memcpy(outgoing.host, address, hostLength);
	outgoing.host[hostLength] = 0;

	outgoing.path = (char*)malloc(strlen(address) - hostLength + 1);
	strcpy(outgoing.path, strchr(address, '/'));

	char* colon = strchr(outgoing.host, ':');
	if (colon)
	{
		char* portText = (char*)malloc(strlen(colon));
		strcpy(portText, colon + 1);
		*colon = 0;
		outgoing.port = atoi(portText);
		free(portText);
	}
	else
		outgoing.port = 80;
	free(address);
}

// 0x000026B0
void HttpClient::readReply()
{
	int dataSize = 0; // bytes in data; only the body once the header is split off
	char* chunk = (char*)malloc(receiveChunk);
	char* data = (char*)malloc(1);
	char* header;
	char statusText[4];
	char contentType[256];
	bool haveHeader = false;
	bool haveLength = false;
	int headerSize = 0;
	int expectedSize = 0;
	int received;

	while ((received = receive(chunk, receiveChunk)) > 0)
	{
		dataSize += received;
		data = (char*)realloc(data, dataSize + 1);
		memcpy(data + dataSize - received, chunk, received);

		if (!haveHeader)
		{
			char* end = strstr(data, "\r\n\r\n");
			if (!end)
			{
				end = strstr(data, "\n\n");
				if (!end)
					continue;
			}

			haveHeader = true;
			headerSize = end - data;
			header = (char*)malloc(headerSize + 1);
			memcpy(header, data, headerSize);
			header[headerSize] = 0;

			// Keep only the body in data.
			if (data[headerSize] == '\n')
			{
				dataSize -= headerSize + 2;
				memmove(data, &data[headerSize + 2], dataSize);
			}
			else
			{
				dataSize -= headerSize + 4;
				memmove(data, &data[headerSize + 4], dataSize);
			}

			char* length = findNoCase(header, "CONTENT-LENGTH:");
			if (length)
			{
				haveLength = true;
				length += 16;
				// expectedSize counts the characters of the number first.
				while (*length != '\n' && *length)
				{
					length++;
					expectedSize++;
				}
				char* number = (char*)malloc(expectedSize + 1);
				memcpy(number, length - expectedSize, expectedSize);
				if (number[expectedSize - 1] == '\r')
					number[expectedSize - 1] = 0;
				else
					number[expectedSize] = 0;
				expectedSize = atoi(number);
				free(number);
				if (expectedSize > largestReply)
				{
					closeConnection();
					error = HttpTooLarge;
					return;
				}
			}
		}

		if (haveLength && dataSize >= expectedSize)
			break;
	}

	closeConnection();
	data[dataSize] = 0;
	free(chunk);

	if (haveHeader && *(int*)header == httpTag)
	{
		// "HTTP/1.x NNN": the status is at a fixed position.
		statusText[0] = header[9];
		statusText[1] = header[10];
		statusText[2] = header[11];
		statusText[3] = 0;

		reply.status = atoi(statusText);
		reply.headerSize = headerSize;
		reply.bodySize = dataSize;
		reply.header = header;
		reply.body = data;
		reply.content = HttpContentHtml;

		if (readHeader("CONTENT-TYPE:", contentType, sizeof(contentType)) == true)
		{
			if (strstr(contentType, "text/html"))
				reply.content = HttpContentHtml;
			else if (strstr(contentType, "text/plain"))
				reply.content = HttpContentPlain;
			else
				reply.content = HttpContentOther;
		}
	}
	else
		error = HttpBadReply;
}

// 0x000029D0
bool HttpClient::connectTo(char* host, int port)
{
	sockaddr_in address;
	hostent* entry = gethostbyname(host);
	if (!entry)
	{
		error = HttpHostNotFound;
		return false;
	}

	memset(&address, 0, sizeof(address));
	memcpy(&address.sin_addr, entry->h_addr_list[0], entry->h_length);
	address.sin_family = entry->h_addrtype;
	address.sin_port = htons(port);

	connection = socket(AF_INET, SOCK_STREAM, 0);
	if (connection < 0)
	{
		error = HttpNoSocket;
		return false;
	}
	if (connect(connection, (sockaddr*)&address, sizeof(address)) < 0)
	{
		closeConnection();
		error = HttpConnectFailed;
		return false;
	}
	return true;
}

// 0x00002A90
void HttpClient::run()
{
	char* text;

	if (!connectTo(outgoing.host, outgoing.port))
		return;

	switch (outgoing.method)
	{
	case HttpGet:
		text = (char*)malloc(strlen(outgoing.path) + strlen(outgoing.host) + strlen(outgoing.referer)
			+ FIXED_SIZE(GET_FORMAT, 4));
		sprintf(text, GET_FORMAT, outgoing.path, USER_AGENT, outgoing.referer, outgoing.host);
		break;
	case HttpHead:
		text = (char*)malloc(strlen(outgoing.path) + strlen(outgoing.host) + strlen(outgoing.referer)
			+ FIXED_SIZE(HEAD_FORMAT, 4));
		sprintf(text, HEAD_FORMAT, outgoing.path, USER_AGENT, outgoing.referer, outgoing.host);
		break;
	case HttpPost:
		text = (char*)malloc(strlen(outgoing.body) + strlen(outgoing.path) + strlen(outgoing.host)
			+ strlen(outgoing.referer) + FIXED_SIZE(POST_FORMAT, 6) + lengthDigits);
		sprintf(text, POST_FORMAT, outgoing.path, USER_AGENT, outgoing.referer, outgoing.host,
			strlen(outgoing.body), outgoing.body);
		break;
	}

	if (!sendText(text))
	{
		free(text);
		return;
	}
	free(text);
	readReply();
}

// 0x00002C70
int HttpClient::request(int method, char* url, char* body, char* referer)
{
	printf("CHttpClient::ProcessURL %s\n", url);
	prepare(method, url, body, referer);
	run();
	return error;
}
