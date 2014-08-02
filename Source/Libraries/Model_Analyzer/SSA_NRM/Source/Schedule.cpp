/// 
///  @file  Schedule.cpp
///  
///  Licensing of this file is governed by the Evolvix Contributors License Agreement 
///  as described at http://evolvix.org/intro/legal
/// 
///  The license chosen for this file is the BSD-3-Clause 
///  ( http://opensource.org/licenses/BSD-3-Clause ):
///  
///  Copyright (c) 6/21/13  Authors and contributors as listed in the corresponding 
///                code repository of this file and associated organizations if applicable.
///                All rights reserved.
////////////////////////////////////////////////////////////////////////////////
///  Redistribution and use in source and binary forms, with or without modification, 
///  are permitted provided that the following conditions are met:
///   - Redistributions of source code must retain the above copyright notice, 
///     this list of conditions and the following disclaimer.
///   - Redistributions in binary form must reproduce the above copyright notice, 
///     this list of conditions and the following disclaimer in the documentation 
///     and/or other materials provided with the distribution.
///   - Neither the names of authors nor the names of their organizations nor 
///     the names of other contributors to the project may be used to endorse or promote 
///     products derived from this software without specific prior written permission.
///  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
///  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED 
///  WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. 
///  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
///  INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, 
///  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, 
///  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF 
///  LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE 
///  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED 
///  OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////////////////
///  @todo      none
///  @bug       none
////////////////////////////////////////////////////////////////////////////////
///  @brief     none
///  @details   none
////////////////////////////////////////////////////////////////////////////////

#include <Evolvix_Headers/Model_Analyzer/SSA_NRM/Schedule.hpp>

namespace NRM = ::Evolvix::Model_Analyzer::NRM;
namespace E   = ::Evolvix;

struct Event {
    std::size_t     index = 0;

    std::size_t     next_event = 0;
    std::size_t     previous_event = 0;

    double          time = -1.0;
};

std::vector<Event> events;

std::size_t         first_event;
std::size_t         last_event;


NRM::Schedule::Schedule(){

    first_event = 0;
    last_event = 0;

    resize_Event_List(40);
}

NRM::Schedule::Schedule(const Evolvix::Event_ID event_id, const double time) {

    if (event_id == 0) {
        throw E::Worker_Exception("An attempt to add an event with event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (time < 0) {
        throw E::Worker_Exception("An attempt to add an event with a negative time was made in the Schedule class. Negative times are not supported.");
    }
    if (event_id < 40) resize_Event_List(40);
    else resize_Event_List(event_id * 2);

    Add_Event(event_id, time);
}

NRM::Schedule::Schedule(const std::size_t number_of_events) {

    resize_Event_List(number_of_events);

    first_event = 0;
    last_event = 0;
}

NRM::Schedule::~Schedule() {}

void NRM::Schedule::Add_Event(const Evolvix::Event_ID event_id, const double time) {

    if (event_id > events.size()) resize_Event_List(events.size() + 10 * (event_id - events.size()));

    if (events[event_id].index == event_id) {
        throw E::Worker_Exception("An attempt to add an event with an event ID that already exists in the schedule class.");
    }
    if (event_id == 0) {
        throw E::Worker_Exception("An attempt to add an event with event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (time < 0) {
        throw E::Worker_Exception("An attempt to add an event with a negative time was made in the Schedule class. Negative times are not supported.");
    }

    events[event_id].index = event_id;

    // Now figure out where it goes

    // If this is the first event in the schedule
    if (first_event == 0) {
        events[event_id].time = time;
        first_event = event_id;
        last_event = event_id;
    }

    // It's not the first, so insert it into the linked list with time 0 and call Update
    // so search logic isn't duplicated here. Update will put it in the right place.
    else {
        events[event_id].time = 0.0;
        events[event_id].next_event = first_event;
        events[first_event].previous_event = event_id;
        first_event = event_id;
        Update_Event(event_id, time);
    }
}

void NRM::Schedule::Update_Event(const Evolvix::Event_ID event_id, const double new_time) {

    if (event_id >= events.size()) {
        throw E::Worker_Exception("An attempt to update an event that doesn't yet exist in the schedule class.");
    }
    if (event_id == 0) {
        throw E::Worker_Exception("An attempt to update event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (events[event_id].index != event_id) {
        throw E::Worker_Exception("An attempt to update an event that doesn't yet exist in the schedule class.");
    }
    if (new_time < 0) {
        throw E::Worker_Exception("An attempt to add an event with a negative time was made in the Schedule class. Negative times are not supported.");
    }

    double previous_time = events[event_id].time;

    std::size_t current_event = event_id;

    // TODO : Figure out how to handle events with the exact same time.  My
    //        guess is it doesn't really happen often enough to care and
    //        that the math sorts itself out. I'm putting the new event
    //        after the old event, just because it seems like the old
    //        event has dibs.

    if (new_time < previous_time) {
        // The time decreased, so see if it's not already the first or if it doesn't change order
        if (!((event_id == first_event) || (events[events[event_id].previous_event].time < new_time))) {
            // If we make it here, it's not the first and it does move at least one position
            bool its_the_new_first_event = false;

            // loop down through the list until the time if greater than the current list index event
            do {
                if (events[current_event].previous_event == 0) {
                    its_the_new_first_event = true;
                    break;
                }
                // move down the list
                current_event = events[current_event].previous_event;
            } while (new_time < events[current_event].time);

            // Either way now, it's moving down in the list, so pull it out from where it was
            extract_Event_From_List(event_id);

            if (its_the_new_first_event) {
                // and add it to the beginning
                insert_Before_Event(event_id, first_event);
            }
            else {
                // insert it into the list after the event pointed to by current_event
                insert_After_Event(event_id, current_event);
            }
        }
    }

    // The time increased or stayed the same
    else {
        // Check if the event moves, if not fall through
        if (!((event_id == last_event) || (events[events[event_id].next_event].time > new_time))) {
            // At this point, the event will be moving up in the list
            bool its_the_new_last_event = false;
            do  {
                if (events[current_event].next_event == 0) {
                    its_the_new_last_event = true;
                    break;
                }
                // advance up the list
                current_event = events[current_event].next_event;

            } while (new_time >= events[current_event].time);

            // Either way now, it's moving up in the list, so pull it out from where it was
            extract_Event_From_List(event_id);

            if (its_the_new_last_event) {
                // Insert it after the last event
                insert_After_Event(event_id, last_event);

            }
            else {
                insert_Before_Event(event_id, current_event);
            }
        }
    }
    // This needs to be here so the logic above works. If it's set earlier, bad things happen.
    events[event_id].time = new_time;
}

void NRM::Schedule::Adjust_All_Events(const double time_shift) {

    std::size_t current_event = first_event;

    while (current_event) {
        events[current_event].time += time_shift;
        current_event = events[current_event].next_event;
    }
}

void NRM::Schedule::Cancel_Event(const Evolvix::Event_ID event_to_cancel) {

    if (event_to_cancel >= events.size()) {
        throw E::Worker_Exception("An attempt to cancel an event that doesn't yet exist was made in the schedule class.");
    }
    if (event_to_cancel == 0) {
        throw E::Worker_Exception("An attempt to cancel event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (events[event_to_cancel].index != event_to_cancel) {
        throw E::Worker_Exception("An attempt to cancel an event that doesn't yet exist in the schedule class.");
    }

    // Pull it out
    extract_Event_From_List(event_to_cancel);

    // And reset the Event struct
    events[event_to_cancel].time = -1.0;
    events[event_to_cancel].index = 0;
    events[event_to_cancel].next_event = 0;
    events[event_to_cancel].previous_event = 0;
}

void NRM::Schedule::Wipe() {

    std::size_t current_event = first_event;
    std::size_t next_event;

    while (current_event) {
        next_event = events[current_event].next_event;
        events[current_event].index = 0;
        events[current_event].time = -1.0;
        events[current_event].next_event = 0;
        events[current_event].previous_event = 0;
        current_event = next_event;
    }
}

bool NRM::Schedule::Scheduled_Event(const Evolvix::Event_ID event_id) {

    if (event_id == 0) {
        throw E::Worker_Exception("A query about event_id 0 in Schedule class was made. ID 0 is reserved.");
    }

    if (event_id >= events.size()) {
        return false;
    }
    return ((events[event_id].index == event_id) ? true : false);
}

Evolvix::Event_ID NRM::Schedule::Next_Event() const {
    return first_event;
}

double NRM::Schedule::Next_Event_Time() const {
    return events[first_event].time;
}

double NRM::Schedule::Event_Time(Evolvix::Event_ID event_id) const {

    if (event_id >= events.size()) {
        throw E::Worker_Exception("An attempt to query an event that doesn't yet exist was made in the schedule class.");
    }
    if (event_id == 0) {
        throw E::Worker_Exception("An attempt to query event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (events[event_id].index != event_id) {
        throw E::Worker_Exception("An attempt to query an event that doesn't yet exist in the schedule class.");
    }

    return events[event_id].time;
}

void NRM::Schedule::resize_Event_List(const std::size_t new_size) {

    events.resize(new_size);
}

void NRM::Schedule::extract_Event_From_List(const E::Event_ID event_to_extract) {

    if (event_to_extract >= events.size()) {
        throw E::Worker_Exception("An attempt to extract an event that doesn't yet exist was made in the schedule class.");
    }
    if (event_to_extract == 0) {
        throw E::Worker_Exception("An attempt to extract event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (events[event_to_extract].index != event_to_extract) {
        throw E::Worker_Exception("An attempt to extract an event that doesn't yet exist in the schedule class.");
    }

    if (first_event == last_event) {
        first_event = last_event = 0;
    }
    else if (event_to_extract == first_event) {
        first_event = events[event_to_extract].next_event;
        events[first_event].previous_event = 0;
    }
    else if (event_to_extract == last_event) {
        last_event = events[event_to_extract].previous_event;
        events[last_event].next_event = 0;
    }
    else {
        // It's not the forst or last event, so extract it from between events
        events[events[event_to_extract].next_event].previous_event = events[event_to_extract].previous_event;
        events[events[event_to_extract].previous_event].next_event = events[event_to_extract].next_event;
    }
}

void NRM::Schedule::insert_After_Event(const E::Event_ID event_to_insert, const E::Event_ID after_this_event) {

    if (event_to_insert >= events.size() || after_this_event >= events.size()) {
        throw E::Worker_Exception("An attempt to insert an event that doesn't yet exist was made in the schedule class.");
    }
    if (event_to_insert == 0 || after_this_event == 0) {
        throw E::Worker_Exception("An attempt to insert event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (events[event_to_insert].index != event_to_insert || events[after_this_event].index != after_this_event) {
        throw E::Worker_Exception("An attempt to insert an event that doesn't yet exist in the schedule class.");
    }

    if (after_this_event == last_event) {
        events[after_this_event].next_event = event_to_insert;
        events[event_to_insert].previous_event = after_this_event;
        events[event_to_insert].next_event = 0;
        last_event = event_to_insert;
    }
    else {
        events[event_to_insert].next_event = events[after_this_event].next_event;
        events[event_to_insert].previous_event = after_this_event;
        events[after_this_event].next_event = event_to_insert;
        events[events[event_to_insert].next_event].previous_event = event_to_insert;
    }
}

void NRM::Schedule::insert_Before_Event(const E::Event_ID event_to_insert, const E::Event_ID before_this_event) {

    if (event_to_insert >= events.size() || before_this_event >= events.size()) {
        throw E::Worker_Exception("An attempt to insert an event that doesn't yet exist was made in the schedule class.");
    }
    if (event_to_insert == 0 || before_this_event == 0) {
        throw E::Worker_Exception("An attempt to insert event_id 0 in Schedule class was made. ID 0 is reserved.");
    }
    if (events[event_to_insert].index != event_to_insert || events[before_this_event].index != before_this_event) {
        throw E::Worker_Exception("An attempt to insert an event that doesn't yet exist in the schedule class.");
    }

    if (before_this_event == first_event) {
        events[before_this_event].previous_event = event_to_insert;
        events[event_to_insert].next_event = before_this_event;
        events[event_to_insert].previous_event = 0;
        first_event = event_to_insert;
    }
    else {
        events[event_to_insert].previous_event = events[before_this_event].previous_event;
        events[event_to_insert].next_event = before_this_event;
        events[before_this_event].previous_event = event_to_insert;
        events[events[event_to_insert].previous_event].next_event = event_to_insert;
    }
}


