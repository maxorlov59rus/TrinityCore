/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "return_to_karazhan.h"

enum ChessNpcs
{
    NPC_CHESS_KING             = 115388,
    NPC_CHESS_QUEEN            = 115395,
    NPC_CHESS_ELEPHANT_HOLY    = 115401,
    NPC_CHESS_ELEPHANT_DARK    = 115402,
    NPC_CHESS_HORSE            = 115406,
    NPC_CHESS_ROOK             = 115407,
};

enum ChessEvents
{
    EVENT_1 = 1,
};

#define SIZE_ONE_BOX  5.9f
#define MAX_X         3941.32f
#define MAX_Y         -2221.06f
#define MIN_X         3899.15f
#define MIN_Y         -2257.75f

// 115406, 115402, 115401, 115407, 115395
class npc_karazhan_chess : public CreatureScript
{
public:
    npc_karazhan_chess() : CreatureScript("npc_karazhan_chess") {}

    struct npc_karazhan_chessAI : public ScriptedAI
    {
        npc_karazhan_chessAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            SetCombatMovement(false);
        }

        EventMap events;

        void Reset() override
        {
            me->SetReactState(REACT_PASSIVE);
            SetCombatMovement(false);
        }

        void JustDied(Unit* /*who*/) override
        {
            if (Creature* king = me->FindNearestCreature(NPC_CHESS_KING, 200.0f, true))
                king->CastSpell(king, 229493);
        }

        void SpellHit(WorldObject* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id != 229468)
                return;
            if (!me->IsAlive())
                return;
            switch (me->GetEntry())
            {
                case NPC_CHESS_HORSE:
                {
                    int8 randx = (urand(1, 2) == 1 ? -1 : 1);
                    int8 randy = (urand(1, 2) == 1 ? -1 : 1);
                    for (uint8 up_down = 0; up_down <= 1; ++up_down)
                    {
                        int8 updown = (up_down == 0 ? -1 : 1) * randx;
                        for (uint8 length_x = 1; length_x <= 2; ++length_x)
                        {
                            float switchx = me->GetPositionX() + updown * length_x * SIZE_ONE_BOX;
                            if (switchx > MIN_X && switchx < MAX_X)
                            {
                                for (uint8 right_left = 0; right_left <= 1; ++right_left)
                                {
                                    int8 rightleft = (right_left == 0 ? -1 : 1) * randy;
                                    float switchy = me->GetPositionY() + rightleft * (3 - length_x) * SIZE_ONE_BOX;
                                    float z = me->GetPositionZ();
                                    if (switchy > MIN_Y && switchy < MAX_Y)
                                    {
                                        me->GetMotionMaster()->MoveJump(0, Position(switchx, switchy, z), 10.0f);
                                        me->m_Events.AddEventAtOffset([this]() -> void
                                        {
                                            me->CastSpell(me, 229298);
                                            me->m_Events.AddEventAtOffset([this]() -> void
                                            {
                                                for (uint8 _up_down = 0; _up_down <= 1; ++_up_down)
                                                {
                                                    int8 _updown = (_up_down == 0 ? -1 : 1);
                                                    for (uint8 _length_x = 1; _length_x <= 2; ++_length_x)
                                                    {
                                                        float _switchx = me->GetPositionX() + _updown * _length_x * SIZE_ONE_BOX;
                                                        if (_switchx > MIN_X && _switchx < MAX_X)
                                                        {
                                                            uint8 _right_left = urand(0, 1);
                                                            int8 _rightleft = (_right_left == 0 ? -1 : 1);
                                                            float _switchy = me->GetPositionY() + _rightleft * (3 - _length_x) * SIZE_ONE_BOX;
                                                            float _z = me->GetPositionZ() + 2.0f;
                                                            if (_switchy > MIN_Y && _switchy < MAX_Y)
                                                                me->CastSpell(Position(_switchx, _switchy, _z), 229564);
                                                        }
                                                    }
                                                }
                                            }, 500ms);
                                        }, 3000ms);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case NPC_CHESS_ELEPHANT_DARK:
                case NPC_CHESS_ELEPHANT_HOLY:
                {
                    int8 randx = (urand(1, 2) == 1 ? -1 : 1);
                    int8 randy = (urand(1, 2) == 1 ? -1 : 1);
                    for (uint8 up_down = 0; up_down <= 1; ++up_down)
                    {
                        int8 updown = (up_down == 0 ? -1 : 1) * randx;
                        for (uint8 right_left = 0; right_left <= 1; ++right_left)
                        {
                            int8 rightleft = (right_left == 0 ? -1 : 1) * randy;
                            uint8 rand_length = urand(0, 4);
                            for (int8 length = 6 - rand_length; length >= 0; --length)
                            {
                                float switchx = me->GetPositionX() + updown * length * SIZE_ONE_BOX;
                                float switchy = me->GetPositionY() + rightleft * length * SIZE_ONE_BOX;

                                if (switchy > MIN_Y && switchy < MAX_Y && switchx > MIN_X && switchx < MAX_X)
                                {
                                    float z = me->GetPositionZ();
                                    me->GetMotionMaster()->MoveJump(0, Position(switchx, switchy, z), 10.0f);
                                    me->m_Events.AddEventAtOffset([this]() -> void
                                    {
                                        me->CastSpell(me, (me->GetEntry() == NPC_CHESS_ELEPHANT_DARK ? 229558 : 229544));
                                        me->m_Events.AddEventAtOffset([this]() -> void
                                        {
                                            for (uint8 _up_down = 0; _up_down <= 1; ++_up_down)
                                            {
                                                int8 _updown = (_up_down == 0 ? -1 : 1);
                                                for (uint8 _right_left = 0; _right_left <= 1; ++_right_left)
                                                {
                                                    int8 _rightleft = (_right_left == 0 ? -1 : 1);
                                                    for (uint8 _length = 0; _length < 6; ++_length)
                                                    {
                                                        float _switchx = me->GetPositionX() + _updown * _length * SIZE_ONE_BOX;
                                                        float _switchy = me->GetPositionY() + _rightleft * _length * SIZE_ONE_BOX;

                                                        if (_switchy > MIN_Y && _switchy < MAX_Y && _switchx > MIN_X && _switchx < MAX_X)
                                                        {
                                                            float _z = me->GetPositionZ();
                                                            me->CastSpell(Position(_switchx, _switchy, _z), (me->GetEntry() == NPC_CHESS_ELEPHANT_DARK ? 229560 : 229546));
                                                        }
                                                        else
                                                            break;
                                                    }
                                                }
                                            }
                                        }, 500ms);
                                    }, 3000ms);
                                    return;
                                }
                                else
                                    break;
                            }
                        }
                    }
                    break;
                }
                case NPC_CHESS_ROOK:
                {
                    int8 rand_move = (urand(1, 2) == 1 ? -1 : 1);
                    int8 rand_v_h = urand(0, 1);
                    for (uint8 vertical_horizont = 0; vertical_horizont <= 1; ++vertical_horizont)
                    {
                        uint8 verhoriz = ((vertical_horizont + rand_v_h) % 2 == 0);
                        for (uint8 sign_ = 0; sign_ <= 1; ++sign_)
                        {
                            int8 sign = (sign_ == 0 ? -1 : 1) * rand_move;
                            uint8 rand_length = urand(0, 4);
                            for (int8 length = 6 - rand_length; length >= 0; --length)
                            {
                                float switchx = me->GetPositionX() + verhoriz * sign * length * SIZE_ONE_BOX;
                                float switchy = me->GetPositionY() + (!verhoriz) * sign * length * SIZE_ONE_BOX;

                                if (switchy > MIN_Y && switchy < MAX_Y && switchx > MIN_X && switchx < MAX_X)
                                {
                                    float z = me->GetPositionZ();
                                    me->GetMotionMaster()->MoveJump(0, Position(switchx, switchy, z), 10.0f);
                                    me->m_Events.AddEventAtOffset([this]() -> void
                                    {
                                        me->CastSpell(me, 229567);
                                        me->m_Events.AddEventAtOffset([this]() -> void
                                        {
                                            for (uint8 _vertical_horizont = 0; _vertical_horizont <= 1; ++_vertical_horizont)
                                            {
                                                for (uint8 _sign_ = 0; _sign_ <= 1; ++_sign_)
                                                {
                                                    int8 _sign = (_sign_ == 0 ? -1 : 1);
                                                    for (uint8 _length = 0; _length < 6; ++_length)
                                                    {
                                                        float _switchx = me->GetPositionX() + _vertical_horizont * _sign * _length * SIZE_ONE_BOX;
                                                        float _switchy = me->GetPositionY() + (!_vertical_horizont) * _sign * _length * SIZE_ONE_BOX;

                                                        if (_switchy > MIN_Y && _switchy < MAX_Y && _switchx > MIN_X && _switchx < MAX_X)
                                                        {
                                                            float _z = me->GetPositionZ();
                                                            me->CastSpell(Position(_switchx, _switchy, _z), 229570);
                                                        }
                                                        else
                                                            break;
                                                    }
                                                }
                                            }
                                        }, 500ms);
                                    }, 3000ms);
                                    return;
                                }
                            }
                        }
                    }
                    break;
                }
                case NPC_CHESS_QUEEN:
                {
                    int8 rand_move = (urand(1, 2) == 1 ? -1 : 1);
                    int8 rand_v_h = urand(0, 1);
                    for (uint8 vertical_horizont = 0; vertical_horizont <= 1; ++vertical_horizont)
                    {
                        uint8 verhoriz = ((vertical_horizont + rand_v_h) % 2 == 0);
                        for (uint8 sign_ = 0; sign_ <= 1; ++sign_)
                        {
                            int8 sign = (sign_ == 0 ? -1 : 1) * rand_move;
                            uint8 rand_length = urand(0, 4);
                            for (int8 length = 6 - rand_length; length >= 0; --length)
                            {
                                float switchx = me->GetPositionX() + verhoriz * sign * length * SIZE_ONE_BOX;
                                float switchy = me->GetPositionY() + (!verhoriz) * sign * length * SIZE_ONE_BOX;

                                if (switchy > MIN_Y && switchy < MAX_Y && switchx > MIN_X && switchx < MAX_X)
                                {
                                    float z = me->GetPositionZ();
                                    me->GetMotionMaster()->MoveJump(0, Position(switchx, switchy, z), 10.0f);
                                    me->m_Events.AddEventAtOffset([this]() -> void
                                    {
                                        me->m_Events.AddEventAtOffset([this]() -> void
                                        {
                                            // like rook
                                            for (uint8 _vertical_horizont = 0; _vertical_horizont <= 1; ++_vertical_horizont)
                                            {
                                                for (uint8 _sign_ = 0; _sign_ <= 1; ++_sign_)
                                                {
                                                    int8 _sign = (_sign_ == 0 ? -1 : 1);
                                                    for (uint8 _length = 0; _length <= 3; ++_length)
                                                    {
                                                        float _switchx = me->GetPositionX() + _vertical_horizont * _sign * _length * SIZE_ONE_BOX;
                                                        float _switchy = me->GetPositionY() + (!_vertical_horizont) * _sign * _length * SIZE_ONE_BOX;

                                                        if (_switchy > MIN_Y && _switchy < MAX_Y && _switchx > MIN_X && _switchx < MAX_X)
                                                        {
                                                            float _z = me->GetPositionZ();
                                                            me->CastSpell(Position(_switchx, _switchy, _z), 229392);
                                                        }
                                                        else
                                                            break;
                                                    }
                                                }
                                            }
                                            // like elephant
                                            for (uint8 _up_down = 0; _up_down <= 1; ++_up_down)
                                            {
                                                int8 _updown = (_up_down == 0 ? -1 : 1);
                                                for (uint8 _right_left = 0; _right_left <= 1; ++_right_left)
                                                {
                                                    int8 _rightleft = (_right_left == 0 ? -1 : 1);
                                                    for (uint8 _length = 0; _length < 5; ++_length)
                                                    {
                                                        float _switchx = me->GetPositionX() + _updown * _length * SIZE_ONE_BOX;
                                                        float _switchy = me->GetPositionY() + _rightleft * _length * SIZE_ONE_BOX;

                                                        if (_switchy > MIN_Y && _switchy < MAX_Y && _switchx > MIN_X && _switchx < MAX_X)
                                                        {
                                                            float _z = me->GetPositionZ();
                                                            me->CastSpell(Position(_switchx, _switchy, _z), 229392);
                                                        }
                                                        else
                                                            break;
                                                    }
                                                }
                                            }
                                        }, 500ms);
                                    }, 3000ms);
                                    return;
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }

        void MovementInform(uint32 /*type*/, uint32 /*id*/) override
        {
            me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 6.24f);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_karazhan_chessAI(creature);
    }
};

// 115388
class npc_karazhan_chess_king : public CreatureScript
{
public:
    npc_karazhan_chess_king() : CreatureScript("npc_karazhan_chess_king") {}

    struct npc_karazhan_chess_kingAI : public ScriptedAI
    {
        npc_karazhan_chess_kingAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            SetCombatMovement(false);
        }

        EventMap events;

        void Reset() override
        {
            me->SetReactState(REACT_PASSIVE);
            SetCombatMovement(false);
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            me->CastSpell(me, 229572);
            me->CastSpell(me, 229470);
        }

        void JustDied(Unit* /*who*/) override
        {
            me->CastSpell(me, 229566);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_1:
                        for (int8 posx = -1; posx <= 1; ++posx)
                            for (int8 posy = -1; posy <= 1; ++posy)
                            {
                                float _switchx = me->GetPositionX() + posx * SIZE_ONE_BOX;
                                float _switchy = me->GetPositionY() + posy * SIZE_ONE_BOX;

                                if (_switchy > MIN_Y && _switchy < MAX_Y && _switchx > MIN_X && _switchx < MAX_X)
                                {
                                    float _z = me->GetPositionZ() + 2.0f;
                                    me->CastSpell(Position(_switchx, _switchy, _z), 229426);
                                }
                            }
                        DoCast(229429);
                        events.RescheduleEvent(EVENT_1, 13000ms);
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_karazhan_chess_kingAI(creature);
    }
};

// 115496
class npc_karazhan_kadghar_intro : public CreatureScript
{
public:
    npc_karazhan_kadghar_intro() : CreatureScript("npc_karazhan_kadghar_intro") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_karazhan_kadghar_introAI(creature);
    }

    struct npc_karazhan_kadghar_introAI : public ScriptedAI
    {
        npc_karazhan_kadghar_introAI(Creature* creature) : ScriptedAI(creature)
        {
            IntroDone = false;
        }

        bool IntroDone;

        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetTypeId() != TYPEID_PLAYER)
                return;

            if (!IntroDone && me->IsWithinDistInMap(who, 10.0f))
            {
                IntroDone = true;
                Talk(0);
                me->m_Events.AddEventAtOffset([this]() -> void
                {
                    Talk(1);
                    me->DespawnOrUnsummon(5000ms);
                }, 5000ms);
            }
        }
    };
};

void AddSC_karazhan_chess()
{
    new npc_karazhan_chess();
    new npc_karazhan_chess_king();
    new npc_karazhan_kadghar_intro();
}
