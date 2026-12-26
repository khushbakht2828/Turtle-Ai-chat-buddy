#pragma once
#include "Response.h"

class MotivationResponse : public Response
{
public:
    // Constructor
    MotivationResponse();

    // Our own version of the parent's virtual function
    std::string getReply() const override;
};