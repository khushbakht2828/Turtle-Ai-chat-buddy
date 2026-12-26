#pragma once
#include "Response.h"

class StudyResponse : public Response
{
public:
    // Constructor
    StudyResponse();

    // Our own version of the parent's virtual function
    std::string getReply() const override;
};