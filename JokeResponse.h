#pragma once
#include "Response.h"

class JokeResponse : public Response
{
public:
    // Constructor
    JokeResponse();

    // Our own version of the parent's virtual function
    std::string getReply() const override;
};