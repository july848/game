/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "cocos2d.h"
#include "controllers/GameController.h"

/**
 * @class AppDelegate
 * @brief 应用程序委托类，负责应用程序生命周期管理和初始化
 * 
 * 主要职责：
 * - 初始化OpenGL上下文属性
 * - 管理应用程序启动、进入后台、进入前台等生命周期事件
 * - 初始化游戏场景和控制器
 * 
 * 使用场景：
 * - Cocos2d-x应用程序入口点
 * - 应用程序生命周期管理
 */
class  AppDelegate : private cocos2d::Application
{
public:
    GameController* gameController;  ///< 游戏控制器指针，管理游戏逻辑

    /**
     * @brief 构造函数
     */
    AppDelegate();
    
    /**
     * @brief 析构函数
     */
    virtual ~AppDelegate();

    /**
     * @brief 初始化OpenGL上下文属性
     * 
     * 设置OpenGL的上下文属性，包括颜色位数、深度缓冲、模板缓冲等
     * 此函数会影响所有平台
     */
    virtual void initGLContextAttrs();

    /**
    @brief    Implement Director and Scene init code here.
    @return true    Initialize success, app continue.
    @return false   Initialize failed, app terminate.
    */
    virtual bool applicationDidFinishLaunching();

    /**
    @brief  Called when the application moves to the background
    @param  the pointer of the application
    */
    virtual void applicationDidEnterBackground();

    /**
    @brief  Called when the application reenters the foreground
    @param  the pointer of the application
    */
    virtual void applicationWillEnterForeground();
};

#endif // _APP_DELEGATE_H_

