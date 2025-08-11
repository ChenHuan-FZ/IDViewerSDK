#pragma once
#include "IDViewerDefines.h"

namespace IDVIEWER
{
	class IDDevice;
	/**
    * @brief The IDImage class 图像数据类
    */
	class ID_VIEWER_API IDImage
	{
	public:
		IDImage(void);
		IDImage(const IDImage &image);
		/**
        * @brief IDImage
        * @param srcImageData 图像数据
        * @param step 步长
        * @param rows 行数(高度)
        * @param cols 列数(宽度)
        * @param channel 通道数
        * @param depth 位深
        */
		IDImage(unsigned char* srcImageData, int step, int rows, int cols, int channel, IDImageType depth);
		~IDImage(void);
	public:
        /**
        * @brief Width 
        * @return 图像数据宽度(图像矩阵列数)
        */
		int Width() const;
        /**
        * @brief Height	
        * @return 图像数据高度(图像矩阵行数)
        */
        int Height() const;
        /**
        * @brief Step
        * @return 步长 每一行数据的字节数
        */
		int Step() const;
        /**
        * @brief DeepCopy 深拷贝
        * @return 
        */
		IDImage DeepCopy() const;
        /**
        * @brief ShallowCopy 浅拷贝
        * @return 
        */
		IDImage ShallowCopy() const;
        /**
        * @brief BitDepth
        * @return 位深 图像矩阵的数据类型深度
        */
		IDImageType BitDepth() const;
		/**
		* @brief Channels
		* @return 图像通道数目
		*/
		int Channels() const;

		unsigned char* ImageData();
        /**
        * @brief CreateImage
        * @param srcImageData 图像数据
        * @param step 步长
        * @param rows 行数(高度)
        * @param cols 列数(宽度)
        * @param channel 通道数
        * @param depth 位深
        * @return
        */
		bool CreateImage(unsigned char* srcImageData, int step, int rows, int cols, int channel, IDImageType depth);

        /**
        * @brief SaveImage 保存图像
        * @param filePath 保存图像的路径
        * @param compression 压缩比率(JPEG/PNG生效)取值[0-10] 
        * @return
        */
        bool SaveImage(const char *filePath, int compression = 6);
		bool SaveImage(const wchar_t *filePath, int compression = 6);

	public:
		IDImage& operator=(const IDImage& image);

	private:
		void *pVar;
	};

	class ID_VIEWER_API VarPoint
	{
	public:
		VarPoint(){}
		VarPoint(double xPoint, double yPoint);
	public:
		double xPoint;
		double yPoint;
	};

	class ID_VIEWER_API VarFlags
	{
	public:
		VarFlags();
		VarFlags(unsigned long long flags);
		void set(unsigned long long flag);
		void unset(unsigned long long flag);
		void reset();
		bool check(unsigned long long flag) const;
		unsigned long long get() const;
	public:
		unsigned long long flags;
	};

	class ID_VIEWER_API VarData
	{
	public:
		VarData();

	public:
		double d;
		string s;
		bool  b;
		VarPoint P;
		VarFlags F;
		vector<double> vl;
		vector<string> vs;
		vector<bool> vb;
		vector<VarPoint> vp;
		unsigned char c;
		float f;
		unsigned short ust;
		unsigned int ui;
		unsigned long ul;
		short st;
		int i;
		long l;
	};

	class ID_VIEWER_API IDVariable
	{

	public:
		void setData(double data, bool setInit = false);
		void setData(char* data, bool setInit = false);
		void setData(string data, bool setInit = false);
		void setData(bool data, bool setInit = false);
		void setData(unsigned int data, bool setInit = false);
		void setData(VarPoint data, bool setInit = false);
		void setData(vector<double> data, bool setInit = false);
		void setData(vector<string> data, bool setInit = false);
		void setData(vector<VarPoint> data, bool setInit = false);
		void setData(vector<bool> data, bool setInit = false);
		void setData(VarFlags data, bool setInit = false);

		double toNumber();
		string toString();
		bool toBool();
		VarPoint toPoint();
		VarFlags toFlags();
		vector<double> toVectorNumber();
		vector<string> toVectorString();
		vector<VarPoint> toVectorPoint();
		vector<bool>	toVectorBool();

	protected:
		VarData initData;
		VarData curData;
	};

	class ID_VIEWER_API IDGeneralParam :public IDVariable
	{

	public:
		IDGeneralParam();
		IDGeneralParam(const IDGeneralParam&);

		//IDGeneralParam& operator=(const IDGeneralParam &);

		explicit IDGeneralParam(double data);
		explicit IDGeneralParam(char* data);
		explicit IDGeneralParam(string data);
		explicit IDGeneralParam(bool data);
		explicit IDGeneralParam(VarPoint data);
		explicit IDGeneralParam(VarFlags data);
		explicit IDGeneralParam(vector<double> data);
		explicit IDGeneralParam(vector<string> data);
		explicit IDGeneralParam(vector<bool> data);
		explicit IDGeneralParam(vector<VarPoint> data);

		explicit IDGeneralParam(unsigned char data);
		explicit IDGeneralParam(float data);
		explicit IDGeneralParam(unsigned short data);
		explicit IDGeneralParam(unsigned int data);
		explicit IDGeneralParam(unsigned long data);
		explicit IDGeneralParam(long data);
		explicit IDGeneralParam(int data);
		explicit IDGeneralParam(short data);

	public:
		void setName(string name);
		string getName();

		IDGeneralParamsType getType();
		void setType(IDGeneralParamsType type);

		void setComment(string comment);
		string getComment();

		int getId();
		void setId(int id);
		void setToInit();

		unsigned char toChar();
		float toFloat();
		unsigned short toUShort();
		unsigned int toUInt();
		unsigned long toULong();
		short toShort();
		int toInt();
		long toLong();
	protected:
		string name;
		IDGeneralParamsType type;
		string  comment;
		int id;
	};

	class ID_VIEWER_API IDCodeParam
	{
	public:
		IDCodeParam();
		IDCodeParam(const IDCodeParam&);
		explicit IDCodeParam(const ID_QRCODE_PARAM& qrCodeParam);
		explicit IDCodeParam(const ID_DMCODE_PARAM& dmCodeParam);
		explicit IDCodeParam(const ID_PDF417CODE_PARAM& pdf417CodeParam);
		explicit IDCodeParam(const ID_BARCODE_PARAM& barCodeParam);
		explicit IDCodeParam(const ID_MICROQR_PARAM& microQRParam);

		IDCodeParam& operator=(const IDCodeParam &);

		void setQRCodeParam(const ID_QRCODE_PARAM& param);
		const ID_QRCODE_PARAM& getQRCodeParam();

		void setDMCodeParam(const ID_DMCODE_PARAM& param);
		const ID_DMCODE_PARAM& getDMCodeParam();

		void setStackedCodeParam(const ID_PDF417CODE_PARAM& param);
		const ID_PDF417CODE_PARAM& getStackedCodeParam();

		void setBarCodeParam(const ID_BARCODE_PARAM& param);
		const ID_BARCODE_PARAM& getBarCodeParam();

		void setMicroQRParam(const ID_MICROQR_PARAM& param);
		const ID_MICROQR_PARAM& getMicroQRParam();

		IDCodeCategory getType();

	private:
		ID_QRCODE_PARAM qrCodeParam;
		ID_DMCODE_PARAM dmCodeParam;
		ID_PDF417CODE_PARAM pdf417CodeParam;
		ID_BARCODE_PARAM barCodeParam;
		ID_MICROQR_PARAM microQRParam;
		IDCodeCategory type;
	};




    /**
    * @brief The IDCallback class			设备回调事件类
    */
	class  IDCallback
	{
	public:
		/**
        * @brief resultNotify				结果回调通知
        * @param device						当前回调设备
        * @param image						采集到的图像
        * @param decodeInfo					解码数据
        */
		virtual void resultNotify(IDDevice *device, IDImage *image,IDDecodeInfo &decodeInfo) = 0;

		/**
		* @brief resultNotify				结果回调通知
		* @param device						当前回调设备
		* @param image						采集到的图像
		*/
		virtual void resultNotify(IDDevice *device, IDImage *image) = 0;
		
        /**
        * @brief eventNotify				事件信息回调
        * @param device						当前回调设备
        * @param eventID					回调事件ID
        */
		virtual void eventNotify(IDDevice *device, long eventID) = 0;
	};

    /**
    * @brief The IDDevice class 设备类
	* 设备相关操作通过该类实现，通过IDVIEWER_CreateDevice获取对应的设备实例
    */
	class IDDevice{

	public:
		/**
        * @brief open						打开当前设备
        * @return							错误码
        */
		virtual long open() = 0;

        /**
        * @brief isOpen						获取设备是否打开状态
        * @return							是否打开
        */
		virtual bool isOpen() = 0;

        /**
        * @brief startRunning				运行当前设备
        * @return							错误码
        */
		virtual long startRunning() = 0;

        /**
        * @brief startDebugging				开始设备开启调试模式
        * @return							错误码
        */
		virtual long startDebugging() = 0;

        /**
        * @brief isRunning					获取当前设备是否已在运行
        * @return							是否运行
        */
		virtual bool isRunning()= 0;

		/**
		* @brief isDebugging				获取当前设备是否已在调试
		* @return							是否运行
		*/
		virtual bool isDebugging() = 0;

		/**
		* @brief isConnected				打开设备后,获取当前设备心跳是否连接
		* @return							是否连接
		*/
		virtual bool isConnected() = 0;

        /**
        * @brief stop						停止设备运行/调试
        * @return							错误码
        */
		virtual long stop() = 0;

        /**
        * @brief close						关闭当前设备
        * @return							错误码
        */
		virtual long close() = 0;

		/**
		* @brief setLasersightEnable		设置使能瞄准器
		* @param enable						是否开启
		* @return							错误码
		*/
		virtual long setLasersightEnable(bool enable) = 0;

        /**
        * @brief captureImage				采集一张图片
        * @param image						采集到的图片
        * @return							错误码
        */
		virtual long captureImage(IDImage *image)= 0;

        /**
        * @brief getDeviceInfo				获取设备信息(SN/MAC/IP/MODEL)
        * @return
        */
		virtual IDDeviceInfo getDeviceInfo() = 0;

        /**
        * @brief getHardWareParams			获取设备硬件信息(采集图像大小、曝光、增益、焦距等等)
        * @return
        */
		virtual IDDeviceHarewareParams getHardWareParams() = 0;

		/**
		* @brief getCurrentHardWareParams   获取当前（实时）设备硬件信息(采集图像大小、曝光、增益、焦距等等)
		* @param params					    当前硬件参数
		* @return							错误码
		*/
		virtual long getCurrentHardWareParams(IDDeviceHarewareParams &params) = 0;

        /**
         * @brief getSolutionList			获取方案列表
         * @param solutions					方案列表
         * @param timeout					超时时间
         * @return							错误码
         */
        virtual long getSolutionList(list<string> &solutions, int timeout = 2000) = 0;

        /**
         * @brief setRunningSolution		设置当前运行方案
         * @param solutionName				方案名称
         * @param timeout					超时时间
         * @return							错误码
         */
        virtual long setRunningSolution(const string &solutionName, int timeout = 2000) = 0;

        /**
         * @brief getRunningSolution		获取当前运行方案
         * @param solutionName				方案名称
         * @param timeout					超时时间
         * @return							错误码
         */
        virtual long getRunningSolution(string &solutionName, int timeout = 2000) = 0;

        /**
         * @brief uploadSolution			上传方案
         * @param solutionData				方案数据
         * @param solutionName				方案名称
         * @param timeout					超时时间
         * @return							错误码
         */
        virtual long uploadSolution(const string &solutionData, const string &solutionName, int timeout = 3000) = 0;

        /**
         * @brief downLoadSolution			下载方案
         * @param solutionData				方案数据
         * @param solutionName				方案名称
         * @param timeout					超时时间
         * @return							错误码
         */
        virtual long downLoadSolution(string &solutionData, const string &solutionName, int timeout = 3000) = 0;

        /**
         * @brief deleteSolution			删除方案
         * @param solutionName				方案名称
         * @param timeout					超时时间
         * @return							错误码
         */
        virtual long deleteSolution(const string &solutionName, int timeout = 2000) = 0;

		/**
		* @brief getROIInfo					获取ROI信息
        * @param roiInfos					获取到的ROI信息
        * @return							错误码
		*/
		virtual long getROIInfo(list<IDROIInfo> &roiInfos) = 0;

		/**
		* @brief deleteROI					删除ROI
		* @param roiIndex					ROI序号
		* @return							错误码
		*/
		virtual long deleteROI(int roiIndex) = 0;

		/**
		* @brief addROI						添加ROI
		* @param roiInfos					添加的ROI信息
		* @return							错误码
		*/
		virtual long addROI(IDROIInfo &roiInfos) = 0;

		/**
		* @brief modifyROI					修改ROI大小
		* @param roiIndex					ROI序号
		* @param topLeftPoint				左上角坐标
		* @param bottomRightPoint			右下角坐标
		* @return							错误码
		*/
		virtual long modifyROI(int roiIndex, IDPoint topLeftPoint, IDPoint bottomRightPoint) = 0;
		
		/**
		* @brief clearROI					清除所有ROI
		* @return							错误码
		*/
		virtual long clearROI() = 0;

		/**
		* @brief setROICodeNum                设置指定 ROI 的码数目
		* @param roiIndex                     ROI序号
		* @param codeNum                      码数目
		* @return                             错误码
		*/
		virtual long setROICodeNum(int roiIndex, int codeNum) = 0;

		/**
		* @brief getAlgorithmROIInfo		获取算法ROI信息
		* @param roiInfos					获取到的ROI信息
		* @return							错误码
		*/
		virtual long getAlgorithmROIInfo(list<IDAlgorithmROI> &roiInfos) = 0;

		/**
		* @brief addAlgorithmROI			添加算法ROI
		* @param roiInfos					添加的ROI信息
		* @return							错误码
		*/
		virtual long addAlgorithmROI(IDAlgorithmROI &roiInfos) = 0;

		/**
		* @brief clearAlgorithmROI			清除所有算法ROI
		* @return							错误码
		*/
		virtual long clearAlgorithmROI() = 0;

		/**
		* @brief deleteROI					删除算法ROI
		* @param roiIndex					ROI序号
		* @return							错误码
		*/
		virtual long deleteAlgorithmROI(int roiIndex) = 0;

		/**
		* @brief modifyROI					修改算法ROI大小
		* @param roiIndex					ROI序号
		* @param topLeftPoint				左上角坐标
		* @param bottomRightPoint			右下角坐标
		* @return							错误码
		*/
		virtual long modifyAlgorithmROI(int roiIndex, IDPoint topLeftPoint, IDPoint bottomRightPoint) = 0;

		/**
		* @brief addImageROI				添加图像ROI
		* @param roiInfos					ROI信息
		* @return						    错误码
		*/
		virtual long addImageROI(IDImageROI &roiInfos) = 0;

		/**
		* @brief deleteImageROI				删除图像ROI
		* @param roiIndex					ROI序号
		* @return						    错误码
		*/
		virtual long deleteImageROI(int roiIndex) = 0;

		/**
		* @brief modifyImageROI			    更新图像ROI
		* @param roiInfos					ROI信息
		* @return							错误码
		*/
		virtual long modifyImageROI(int roiIndex, IDPoint topLeftPoint, IDPoint bottomRightPoint) = 0;

		/**
		* @brief getImageROIs			    获取图像ROI
		* @param roiInfos				    ROI信息列表
		* @return							错误码
		*/
		virtual long getImageROIs(std::list<IDImageROI> &roiInfos) = 0;

		/**
		* @brief clearImageROI				清除所有图像ROI
		* @return							错误码
		*/
		virtual long clearImageROI() = 0;

		/**
		* @brief addCodeType				添加码制
		* @param type						码制类型
		* @return						    错误码
		*/
		virtual long addCodeType(IDCodeType type) = 0;

		/**
		* @brief deleteCodeType				删除码制
		* @param type						码制类型
		* @return							错误码
		*/
		virtual long deleteCodeType(IDCodeType type) = 0;

		/**
		* @brief clearCodeType				清除所有码制
		* @return							错误码
		*/
		virtual long clearCodeType() = 0;

		/**
		* @brief getCodeTypes				获取码制信息列表
		* @param codeTypeInfos				码制信息列表
		* @return							错误码
		*/
		virtual long getCodeTypes(std::set<IDCodeType> &codeTypeInfos) = 0;

		/**
		* @brief getCodeCategoryParams      获取条码算法信息
		* @param codeParams					条码参数信息列表
		* @return							错误码
		*/
		virtual long getCodeCategoryParams(std::map<IDCodeCategory, IDCodeParam> &codeParams) = 0;

		/**
		* @brief setCodeCategoryParam       设置条码算法参数
		* @param codeType					条码类型
		* @param codeParam					条码参数信息
		* @return							错误码
		*/
		virtual long setCodeCategoryParam(IDCodeCategory codeType, const IDCodeParam &codeParam) = 0;

		/**
		* @brief setAlgorithmParams         设置算法参数
		* @param algorithmParam				算法参数信息
		* @return							错误码
		*/
		virtual long setAlgorithmParams(IDAlgorithmParam &algorithmParam) = 0;

		/**
		* @brief getAlgorithmParams         获取算法参数
		* @param algorithmParam				算法参数信息
		* @return							错误码
		*/
		virtual long getAlgorithmParams(IDAlgorithmParam &algorithmParam) = 0;

		/**
		* @brief addOCR						添加OCR
		* @param params						OCR参数信息
		* @return
		*/
		virtual long addOCR(const IDOCRParams& param) = 0;

		/**
		* @brief deleteOCR					删除OCR
		* @param ocrID						参数序号	
		* @return
		*/
		virtual long deleteOCR(int ocrID) = 0;

		/**
		* @brief getOCRParams				获取所有OCR参数
		* @param ocrParams					OCR参数信息
		* @return
		*/
		virtual long getOCRParams(list<IDOCRParams> &ocrParams) = 0;

		/**
		* @brief getSolutionImageParams		获取当前方案图像设置页参数
		* @param solutionImage				图像页参数
		* @return							错误码
		*/
		virtual long getSolutionImageParams(IDSolutionImage &solutionImage) = 0;
		
		/**
		* @brief appendLastImageParam		基于最后一个参数节点新增图像参数组
		* @return							错误码
		*/
		virtual long appendLastImageParam() = 0;

		/**
		* @brief deleteImageParamAtIndex	删除图像参数组
		* @param paramIndex					参数组序号
		* @return							错误码
		*/
		virtual long deleteImageParamAtIndex(int paramIndex) = 0;

		/**
		* @brief setImageParamEnabled	    使能参数组
		* @param paramIndex					参数组序号
		* @param enabled					启用/停用
		* @return							错误码
		*/
		virtual long setImageParamEnabled(int paramIndex, bool enabled) = 0;

		/**
		* @brief getFocusLocation			获取焦距位置
		* @param focusLocation				返回焦距位置
		* @return							错误码
		*/
		virtual long getFocusLocation(int *focusLocation) = 0;

		/**
		* @brief autoFocus					自动对焦
		* @param focusLocation				返回焦距位置
		* @return							错误码
		*/
		virtual long autoFocus(int paramIndex,int *focusLocation) = 0;

		/**
		* @brief autoTune					自动调谐（结果未返回）
		* @param maxExposure				最大曝光值
		* @param focusPositionMode			对焦位置调整模式
		* @param codeTypeLimitMode			码类型限制模式
		* @return							错误码
		*/
		virtual long autoTune(double maxExposure, IDFocusPositionMode focusPositionMode, IDCodeTypeLimitMode codeTypeLimitMode) = 0;

		/**
		* @brief setFocusLocation			设置焦距位置
		* @param paramIndex					参数组
		* @param focusLocation				焦距位置
		* @return							错误码
		*/
		virtual long setFocusLocation(int paramIndex,int focusLocation) = 0;

		/**
		* @brief setAutoExposureEnabled		设置使能自动曝光
		* @param enabled			    	是否启用自动曝光，`true` 为启用，`false` 为禁用
		* @return							错误码
		*/
		virtual long setAutoExposureEnabled(bool enabled) = 0;

		/**
		* @brief setExposure				设置曝光
		* @param paramIndex					参数组
		* @param exposure					曝光值
		* @return							错误码
		*/
		virtual long setExposure(int paramIndex, double exposure) = 0;

		/**
		* @brief getExposure				获取当前曝光
		* @param exposure					曝光值
		* @return							错误码
		*/
		virtual long getExposure(double *exposure) = 0;

		/**
		* @brief setAutoGainEnabled			设置使能自动增益 
		* @param enabled				    是否启用自动增益，`true` 为启用，`false` 为禁用
		* @return					    	错误码
		*/
		virtual long setAutoGainEnabled(bool enabled) = 0;

		/**
		* @brief setGain					设置增益
		* @param paramIndex					参数组
		* @param gain						增益
		* @return							错误码
		*/
		virtual long setGain(int paramIndex, int gain) = 0;

		/**
		* @brief getGainCount				获取增益列表个数
		* @param count						增益列表个数
		* @return							错误码
		*/
		virtual long getGainCount(int *count) = 0;

		/**
		* @brief getGain					获取当前增益
		* @param gain						增益
		* @return							错误码
		*/
		virtual long getGain(int *gain) = 0;

		/**
		* @brief getGain					获取当前增益
		* @param paramIndex					参数组
		* @param gain						增益值
		* @return							错误码
		*/
		virtual long getGain(int paramIndex, double *gain) = 0;

		/**
		* @brief getGain					获取增益列表中指定下标对应的增益值
		* @param index					    增益值在列表中的索引
		* @param gain						增益值
		* @return							错误码
		*/
		virtual long getGainValueByIndex(int index, double *gain) = 0;

		/**
		* @brief setGamma					设置伽马
		* @param paramIndex					参数组
		* @param gamma						伽马值
		* @return							错误码
		*/
		virtual long setGamma(int paramIndex, double gamma) = 0;

		/**
		* @brief getGamma					获取当前伽马
		* @param gamma						伽马值
		* @return							错误码
		*/
		virtual long getGamma(double *gamma) = 0;

		/**
		* @brief setIlluminate				设置通道亮度
		* @param paramIndex					参数组
		* @param channle					通道数，设置-1或小于0，表示同时设置所有通道
		* @param value						亮度值
		* @return							错误码
		*/
		virtual long setIlluminate(int paramIndex, int channel, int value) = 0;

		/**
		* @brief setIlluminate				获取通道亮度
		* @param channle					通道号
		* @param value						获取到的亮度值
		* @return							错误码
		*/
		virtual long getIlluminate(int channel, int *value) = 0;

		/**
		* @brief setIlluminateEnable		设置通道使能
		* @param paramIndex					参数组
		* @param channle					通道数，设置-1或小于0，表示同时设置所有通道
		* @param enable						是否开启
		* @return							错误码
		*/
		virtual long setIlluminateEnable(int paramIndex, int channel, bool enable) = 0;

		/**
		* @brief setDIParam					设置DI参数
		* @param pin						引脚编号
		* @param params						DI参数信息
		* @return
		*/
		virtual long setDIParam(unsigned int pin, const IDDIParams &params) = 0;

		/**
		* @brief addDIParam					添加DI参数
		* @param params						DI参数信息
		* @return
		*/
		virtual long addDIParam(const IDDIParams& param) = 0;

		/**
		* @brief setDOParam					设置DO参数
		* @param pin						引脚编号
		* @param params						DO参数信息
		* @return
		*/
		virtual long setDOParam(unsigned int pin, const IDDOParams &params) = 0;

		/**
		* @brief addDOParam					添加DO参数
		* @param params						DO参数信息
		* @return
		*/
		virtual long addDOParam(const IDDOParams& param) = 0;

		/**
		* @brief getIOConfigAllParams		获取所有IO参数信息
		* @param inputParams				IO输入参数信息
		* @param outputParams				IO输出参数信息
		* @return
		*/
		virtual long getIOConfigAllParams(list<IDDIParams> &inputParams, list<IDDOParams> &outputParams) = 0;

        /**
         * @brief getTriggerAllParams		获取所有触发参数
         * @param triggerParams				触发源/信号/模式等参数
         * @param hardwareTrigger			硬件触发参数	
         * @param tcpServerTrigger			tcp服务器触发参数
         * @param tcpClientTrigger			tcp客户端触发参数
         * @param serialPortTrigger			串口参数
         * @param udpTrigger                UDP触发参数
         * @return
         */
		virtual long getTriggerAllParams(IDTriggerParams &triggerParams, IDHardwareTrigger &hardwareTrigger, 
			IDTcpServerTrigger &tcpServerTrigger, IDTcpClientTrigger &tcpClientTrigger, IDSerialPortTrigger &serialPortTrigger, IDUDPTrigger &udpTrigger) = 0;

        /**
         * @brief getDataconfigAllParams		获取所有数据处理参数
         * @param filterInfo					过滤部分参数
         * @param filterRules					过滤规则参数
		 * @param dataConfig					数据配置参数
		 * @return
         */
		virtual long getDataconfigAllParams(IDFilterInfo &filterInfo, IDFilterRules &filterRules, IDDataConfig &dataConfig) = 0;

        /**
         * @brief getCommunicationAllParams		获取所有通信参数
         * @param tcpServerInfo					tcp服务器
         * @param tcpClientInfo					tcp客户端
         * @param serialPortInfo				串口信息
         * @param keyboardInfo					键盘输出信息
         * @param eipConfig						eip配置信息
         * @param modbusConfig					modbus配置信息
         * @param profinetConfig				profinet配置信息
         * @param ftpConfig						FTP配置信息
         * @param webpageConfig					网页端配置信息
         * @param finsConfig					fin配置信息
         * @param httpConfig					http通信配置信息
         * @param networkingConfig				网络配置信息
         * @return
         */
		virtual long getCommunicationAllParams(IDTcpServerCommunication &tcpServerInfo, IDTcpClientCommunication &tcpClientInfo, IDSerialPortCommunication &serialPortInfo, 
			IDKeyboardConfig &keyboardInfo, IDEipConfig &eipConfig, IDModbusConfig &modbusConfig, IDProfinetConfig &profinetConfig, IDFtpConfig &ftpConfig, IDWebpageConfig &webpageConfig,
			IDFinsConfig &finsConfig, IDHttpConfig &httpConfig, IDNetworkingConfig &networkingConfig) = 0;

		/**
		* @brief getCommunicationAllParams		获取所有通信参数
		* @param tcpServerInfo					tcp服务器
		* @param tcpClientInfo					tcp客户端
		* @param serialPortInfo					串口信息
		* @param keyboardInfo					键盘输出信息
		* @param eipConfig						eip配置信息
		* @param modbusConfig					modbus配置信息
		* @param profinetConfig					profinet配置信息
		* @param ftpConfig						FTP配置信息
		* @param webpageConfig					网页端配置信息
		* @param finsConfig						fin配置信息
		* @param httpConfig						http通信配置信息
		* @param networkingConfig				网络配置信息
		* @param mcConfig						MC配置信息
		* @param udpConfig						UDP配置信息
		* @return
		*/
		virtual long getCommunicationAllParams(IDTcpServerCommunication &tcpServerInfo, IDTcpClientCommunication &tcpClientInfo, IDSerialPortCommunication &serialPortInfo,
			IDKeyboardConfig &keyboardInfo, IDEipConfig &eipConfig, IDModbusConfig &modbusConfig, IDProfinetConfig &profinetConfig, IDFtpConfig &ftpConfig, IDWebpageConfig &webpageConfig,
			IDFinsConfig &finsConfig, IDHttpConfig &httpConfig, IDNetworkingConfig &networkingConfig, IDMcConfig &mcConfig, IDUdpConfig &udpConfig) = 0;

		/**
		* @brief setFilterRules					设置过滤规则
		* @param filterRules					过滤规则
		* @return
		*/
		virtual long setFilterRules(IDFilterRules &filterRules) = 0;
		
		/**
		* @brief setFilterRules					删除过滤规则
		* @return
		*/
		virtual long removeFilterRules() = 0;

		/**
		* @brief addEnvironmentVariable			添加一个环境变量
		* @param varName						环境变量名称
		* @param varValue						环境变量对应的值
		*/
		virtual long addEnvironmentVariable(const std::string &varName, const IDGeneralParam &varValue) = 0;

		/**
		* @brief deleteEnvironmentVariable		删除指定环境变量
		* @param varName					    要删除的环境变量名称
		*/
		virtual long deleteEnvironmentVariable(const std::string &varName) = 0;

		/**
		* @brief getEnvironmentVariables		获取所有环境变量
		* @param envMap							返回的环境变量键值对，key 为变量名，value 为变量值
		*/
		virtual long getEnvironmentVariables(std::map<std::string, IDGeneralParam> &envMap) = 0;

		/**
		* @brief getEnvironmentVariableNames	获取所有环境变量名
		* @param varNames						环境变量名列表
		* @return
		*/
		virtual long getEnvironmentVariableNames(std::list<std::string> &varNames) = 0;

		/**
		* @brief getEnvironmentVariable			根据变量名获取环境变量的值
		* @param varName						环境变量名称
		* @param varValue						环境变量对应的值
		* @return
		*/
		virtual long getEnvironmentVariable(const std::string &varName, IDGeneralParam &varValue) = 0;

		/**
		* @brief openMC							打开MC
		* @param mode                           MC 品牌型号（取值范围：(Mitsubishi_L:0,Mitsubishi_Q:1,Mitsubishi_R:2,Mitsubishi_A:4,Mitsubishi_Fx3U:5,Mitsubishi_Fx5U:6)）
		* @param format                         MC 格式 （取值范围：BIN:0,ASCII:1）
		* @param ip	                            MC IP地址
		* @param port	                        MC 端口
		* @param startAddress                   MC 起始地址
		* @param resultSwap                     MC 结果交换
		* @param resultSize                     MC 结果大小
		* @param timeout                        MC MC结果超时(预留)
		*/
		virtual long openMC(IDMcBrandModel mode, IDMcDataFormat format, string ip, int port, int startAddress, bool resultSwap, int resultSize, int timeout) = 0;

		/**
		* @brief closeMC						关闭MC
		* @param
		*/
		virtual long closeMC() = 0;

		/**
		* @brief getMcInfo						获取当前MC连接配置信息
		* @param mode                           MC品牌型号
		* @param format                         MC格式（BIN/ASCII）
		* @param ip                             MC的IP地址
		* @param port                           MC的端口
		* @param startAddress                   MC起始地址
		* @param resultSwap                     MC结果交换配置
		* @param resultSize                     MC结果大小
		* @param timeout                        MC结果超时时间
		*/
		virtual long getMcInfo(IDMcBrandModel *mode, IDMcDataFormat *format, std::string &ip, int* port, int* startAddress, bool* resultSwap, int* resultSize, int* timeout) = 0;

		/**	
		* @brief setParamValue					设置方案参数
		* @param paramName						参数名枚举值
		* @param generalParam					参数取值
		* @return
		*/
		virtual long setParamValue(IDGeneralParamsName paramName,IDGeneralParam &generalParam) = 0;

		/**
		* @brief getParamValue					获取方案参数
		* @param paramName						参数名枚举值
		* @param generalParam					参数取值
		* @return
		*/
		virtual long getParamValue(IDGeneralParamsName paramName, IDGeneralParam &generalParam) = 0;

		/**
		* @brief setConfigValue					设置配置参数
		* @param paramName						参数名枚举值
		* @param generalParam					参数取值
		* @return
		*/
		virtual long setConfigValue(IDConfigParamsName paramName, IDGeneralParam &generalParam) = 0;

		/**
		* @brief getConfigValue					获取配置参数
		* @param paramName						参数名枚举值
		* @param generalParam					参数取值
		* @return
		*/
		virtual long getConfigValue(IDConfigParamsName paramName, IDGeneralParam &generalParam) = 0;

		/**
		* @brief localUpgrade					升级读码器(暂未实现)
		* @param filePath						升级文件路径
		* @return
		*/
		virtual long localUpgrade(const string &filePath) = 0;

		/**
		* @brief getUpgradeProcess				获取升级进度(暂未实现)
		* @param process						升级进度百分比 
		* @return
		*/
		virtual long getUpgradeProcess(unsigned int process) = 0;
	
		/**
		* @brief downLoadCurrentSolution		下载当前方案 参数设置为临时设置，需要调用该方法才能保存到设备离线生效
		*/
		virtual long downLoadCurrentSolution() = 0;

        /**
        * @brief release						释放设备 设备不再使用时,须要释放当前设备
        */
		virtual void release() = 0;

	public:
        /**
        * @brief registCallBackClass			注册事件回调类
        * @param callbackCls					事件回调类
        * @return
        */
		virtual long registCallBackClass(IDCallback *callbackCls) = 0;
	};

#ifdef __cplusplus
    extern "C" {
#endif
    /**
    * @brief IDVIEWER_Init 使用SDK其他功能前需要先调用该初始化方法
	* @return 错误码
    */
	ID_VIEWER_API long IDVIEWER_Init();

    /**
    * @brief IDVIEWER_DiscoveryDevices 扫描设备列表
	* @param deviceList	返回获取的设备列表
    * @param discoveryTime 扫描周期,默认200(单位毫秒)
    * @return 错误码
    */
	ID_VIEWER_API long IDVIEWER_DiscoveryDevices(list<IDDeviceInfo> &deviceList,unsigned int discoveryTime = 200);


	/**
    * @brief IDVIEWER_SetIP 设置IP 设置IP后需要重新扫描
    * @param deviceInfo 当前设备信息
    * @param iPv4	新的IP地址
    * @param mask	新的MASK地址
    * @param gateway 新的网关地址
    * @param isStatic 是否设置静态IP(false为临时IP)
    * @return 错误码
    */
	ID_VIEWER_API long IDVIEWER_SetIP(IDDeviceInfo &deviceInfo, string iPv4, string mask, string gateway,bool isStatic);

    /**
    * @brief IDVIEWER_CreateDevice CreateDevice 创建设备
    * @param deviceInfo 当前设备信息
    * @param device 创建的设备指针
    * @return 错误码
    */
	ID_VIEWER_API long IDVIEWER_CreateDevice(IDDeviceInfo &deviceInfo, IDDevice** device);

		/**
        * @brief IDVIEWER_CreateDevice IDVIEWER_CreateDeviceBySN 根据SN创建设备
		* @param cameraSN 当前设备SN
		* @param device 创建的设备指针
		* @return 错误码
		*/
		ID_VIEWER_API long IDVIEWER_CreateDeviceBySN(string cameraSN, IDDevice** device);

		/**
        * @brief IDVIEWER_CreateDevice IDVIEWER_CreateDeviceByIP 根据IP创建设备
		* @param cameraIP 当前设备IP
		* @param device 创建的设备指针
		* @return 错误码
		*/
		ID_VIEWER_API long IDVIEWER_CreateDeviceByIP(string cameraIP, IDDevice** device);

		/**
		* @brief IDVIEWER_UnInit 使用完SDK后调用释放资源
		* @return 错误码
		*/
		ID_VIEWER_API long IDVIEWER_UnInit();
#ifdef __cplusplus
    }
#endif
}
