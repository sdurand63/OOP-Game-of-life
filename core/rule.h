#pragma once
#include<iostream>
using namespace std;

class Rule{

public:
    virtual ~Rule() = default;
    virtual bool applyRule(int cpt, bool state) = 0;
    virtual string getRuleName() = 0;
    virtual string getDescription() = 0;
    virtual Rule* clone() const = 0;
};

class Standard : public Rule{
public:
    bool applyRule(int cpt, bool state) override {
        if(state){
            return (!(cpt == 2 || cpt == 3));
        }
        else{
            return (cpt == 3);
        }
    }

    string getRuleName() override {
        return "Standard";
    }
    string getDescription() override {
        return "B3S23";
    }
    Rule* clone() const override {
        return new Standard(*this);
    }
};


class EasyMode : public Rule{
public:
    bool applyRule(int cpt, bool state) override {
        if(state){
            return (!(cpt == 2 || cpt == 3 || cpt ==4 || cpt ==5));
        }
        else{
            return (cpt == 3);
        }
    }

    string getRuleName() override {
        return "EasyMode";
    }
    string getDescription() override {
        return "B3S2345";
    }
    Rule* clone() const override {
        return new EasyMode(*this);
    }
};