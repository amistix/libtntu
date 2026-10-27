#pragma once

namespace tntu {
    enum class auth_status {
        success,
        invalid_credentials,
        already_logged_in,
        unknown_error
    };  
}
